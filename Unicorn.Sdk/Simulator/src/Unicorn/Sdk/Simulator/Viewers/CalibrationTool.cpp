#define BOOST_BIND_NO_PLACEHOLDERS

#include "CalibrationTool.hpp"

#include <opencv2/core/ocl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/calib3d.hpp>

#include <OgreCamera.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreRenderWindow.h>

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Viewers;

const cv::Size2i CalibrationTool::ChessboardPatternSize(6, 7);
const cv::Size2d CalibrationTool::ChessboardSquareSizeInMeters(0.027, 0.027);

vector<cv::Point3f> CalibrationTool::GenerateChessboardCornersObj()
{
	vector<cv::Point3f> corners;
	corners.reserve(ChessboardPatternSize.width * ChessboardPatternSize.height);

	for (int y = 0; y < ChessboardPatternSize.height; ++y)
	{
		for (int x = 0; x < ChessboardPatternSize.width; ++x)
		{
			corners.emplace_back
			(
				x*ChessboardSquareSizeInMeters.width,
				y*ChessboardSquareSizeInMeters.height,
				0
			);
		}
	}

	return corners;
}

const vector<cv::Point3f> CalibrationTool::ChessboardCornersObj(GenerateChessboardCornersObj());

CalibrationTool::CalibrationTool
(
	Ogre::RenderWindow *window,
	OIS::InputManager* inputManager,
	unique_ptr<ArCameraSet> arCameraSet
) :
	mCurrentState(State::NotFinding),
	mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mWindow(window),
	mInputManager(inputManager),
	mCamera(GetSceneNode()->getCreator()->createCamera("Camera"))
{
	mKeyboard = static_cast<OIS::Keyboard*>(mInputManager->createInputObject(OIS::OISKeyboard, true));
	mKeyboard->setGrab(false);
	mKeyboard->capture();
	mKeyboard->setEventCallback(this);

	if (mArCameraSet)
	{
		std::function<bool(ArCamera &camera, cv::UMat &in, cv::UMat &out)> handler = bind(&CalibrationTool::FindChessboard, this, _1, _2, _3);
		mArCameraSet->SetCalibrationHandler(move(handler));
	}

	mCamera->setNearClipDistance(0.001);

	auto cameraNode = GetSceneNode()->createChildSceneNode();
	cameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);
	cameraNode->attachObject(mCamera);

	mWindow->removeAllViewports();

	mViewportLeft =
		unique_ptr<Ogre::Viewport>
		(
			mWindow->addViewport
			(
				mCamera,
				0,
				0.0, 0.0, 0.5, 1.0
			)
		);

	mViewportRight =
		unique_ptr<Ogre::Viewport>
		(
			mWindow->addViewport
			(
				mCamera,
				1,
				0.5, 0.0, 0.5, 1.0
			)
		);

	mViewportLeft->setAutoUpdated(false);
	mViewportLeft->setBackgroundColour(Ogre::ColourValue::Red);
	mViewportRight->setAutoUpdated(false);
	mViewportRight->setBackgroundColour(Ogre::ColourValue::Blue);

	mCamera->setAspectRatio
	(
		Ogre::Real(mViewportLeft->getActualWidth()) / Ogre::Real(mViewportLeft->getActualHeight())
	);
}

CalibrationTool::~CalibrationTool()
{
	mKeyboard->setEventCallback(nullptr);
}

void CalibrationTool::Update()
{
	mKeyboard->capture();

	mArCameraSet->Update();

	if ((mCurrentState & State::Recording) == State::Recording)
	{
		RecordPoints();
		//mCurrentState = State::Finding;
	}

	mArCameraSet->PrepareForRendering(StereoChannel::Left);
	mViewportLeft->update();
	mArCameraSet->PrepareForRendering(StereoChannel::Right);
	mViewportRight->update();

	mWindow->swapBuffers();
}

double CalibrationTool::GetAverageFps()
{
	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	return mWindow->getStatistics().avgFPS;
}

shared_ptr<TextCaret> CalibrationTool::ConsiderCaret
(
	TextFeatureBase *target,
	const vec<Length, 3> &relativePosition
)
{
	return nullptr;
}

bool CalibrationTool::FindChessboard(ArCamera &camera, cv::UMat &in, cv::UMat &out)
{
	// std::unordered_map<...>::operator[] inserts if not found.
	auto &foundChessboardCorners = mChessboardCorners[&camera];

	if (!foundChessboardCorners)
		foundChessboardCorners.emplace();

	if
	(
		bool(mCurrentState & State::Finding) and
		cv::findChessboardCorners
		(
			in,
			ChessboardPatternSize,
			*foundChessboardCorners,
			cv::CALIB_CB_ADAPTIVE_THRESH |
			cv::CALIB_CB_NORMALIZE_IMAGE |
			cv::CALIB_CB_FAST_CHECK
		)
	)
	{
		in.copyTo(out);

		cv::Mat frameGray;
		cv::cvtColor(in, frameGray, cv::COLOR_BGR2GRAY);

		cv::cornerSubPix
		(
			frameGray,
			*foundChessboardCorners,
			cv::Size2i(11, 11),
			cv::Size2i(-1, -1),
			cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 32, 0.001)
		);

		cv::drawChessboardCorners
		(
			out,
			ChessboardPatternSize,
			*foundChessboardCorners,
			true
		);

		return true;
	}
	else
	{
		foundChessboardCorners = nullopt;
		return false;
	}
}

void CalibrationTool::RecordPoints()
{
	//const auto monoCamera = mArCameraSet->GetMonoCamera();
	const auto leftCamera = mArCameraSet->GetLeftCamera();
	const auto rightCamera = mArCameraSet->GetRightCamera();
	//const auto leftCamera = monoCamera;
	//const auto rightCamera = monoCamera;

	cout << endl;

	if (leftCamera && rightCamera)
	{
		const auto &cornersLeftImg = mChessboardCorners[leftCamera];
		const auto &cornersRightImg = mChessboardCorners[rightCamera];

		cv::Matx33d rotation;
		cv::Vec3d translation;
		cv::Matx33d essential;
		cv::Matx33d fundamental;

		if (cornersLeftImg && cornersRightImg)
		{
			mObjectPoints.push_back(ChessboardCornersObj);
			mImageLeftPoints.push_back(*cornersLeftImg);
			mImageRightPoints.push_back(*cornersRightImg);

			cout << "POINTS RECORDED" << endl;

			cv::Mat camLMat = cv::Mat_<double>::eye(3, 3);
			cv::Mat camRMat = cv::Mat_<double>::eye(3, 3);
			cv::Mat camLDistcoefs = cv::Mat(cv::Vec4d::zeros());
			cv::Mat camRDistcoefs = cv::Mat(cv::Vec4d::zeros());

			double result =
				cv::stereoCalibrate
				(
					mObjectPoints,
					mImageLeftPoints,
					mImageRightPoints,
					camLMat, camLDistcoefs,
					camRMat, camRDistcoefs,
					cv::Size2i(1920, 1080), // This value should be unused since it is only for calculated the intrinsic matrix.
					rotation,
					translation,
					essential,
					fundamental,
					cv::CALIB_FIX_INTRINSIC,
					cv::TermCriteria(cv::TermCriteria::EPS + cv::TermCriteria::COUNT, 32, 0.001)
				);

			cout << "RMS?:        " << result << endl;
			cout << "Translation: " << translation << endl;
			cout << "Rotation:    " << rotation << endl;

			cv::FileStorage fs("ArCameraSet.xml", cv::FileStorage::WRITE);

			fs << "translation" << translation;
			fs << "rotation" << rotation;
			fs << "essential" << essential;
			fs.release();
		}
		else
			cout << "CHESSBOARD NOT FOUND IN BOTH CAMERAS" << endl;
	}
	else
		cout << "MISSING LEFT AND/OR RIGHT CAMERA" << endl;

	cout << endl;
}

bool CalibrationTool::keyPressed(const OIS::KeyEvent &arg)
{
	switch (arg.key)
	{
		case OIS::KeyCode::KC_UP:
			mCurrentState = State::NotFinding;
			break;
		case OIS::KeyCode::KC_DOWN:
			mCurrentState = State::Finding;
			break;
		case OIS::KeyCode::KC_SPACE:
		case OIS::KeyCode::KC_RETURN:
		case OIS::KeyCode::KC_NUMPADENTER:
			switch (mCurrentState)
			{
				case State::NotFinding:
					mCurrentState = State::Finding;
					break;
				case State::Finding:
					mCurrentState = State::Recording;
					break;
				case State::Recording:
				default:
					mCurrentState = State::NotFinding;
					break;
			}
			break;
		default:
			break;
	}

	return true;
}

bool CalibrationTool::keyReleased(const OIS::KeyEvent &arg)
{
	return true;
}
