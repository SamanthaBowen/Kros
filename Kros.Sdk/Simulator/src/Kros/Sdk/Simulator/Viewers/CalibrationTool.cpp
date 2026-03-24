/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

// TODO: Turn this code into a demo app instead of a separate viewer.
/*
#define BOOST_BIND_NO_PLACEHOLDERS

#include "CalibrationTool.hpp"

#include <opencv2/core/ocl.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>
#include <opencv2/calib3d.hpp>

using namespace std;
using namespace std::filesystem;
using namespace std::placeholders;

using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Viewers;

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

	const auto *const arCameraMono = mArCameraSet->GetMonoCamera();
	const auto *const arCameraLeft = mArCameraSet->GetLeftCamera();
	const auto *const arCameraRight = mArCameraSet->GetRightCamera();

	if (arCameraLeft && arCameraRight)
	{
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
	}
	else if (arCameraMono)
	{
		mViewportMono =
			unique_ptr<Ogre::Viewport>
			(
				mWindow->addViewport
				(
					mCamera,
					0,
					0.0, 0.0, 1.0, 1.0
				)
			);
	}

	const Ogre::Viewport *exampleViewport;

	if (mViewportMono)
	{
		mViewportMono->setAutoUpdated(false);
		mViewportMono->setBackgroundColour(Ogre::ColourValue::Green);
		exampleViewport = mViewportMono.get();
	}
	
	if (mViewportLeft)
	{
		mViewportLeft->setAutoUpdated(false);
		mViewportLeft->setBackgroundColour(Ogre::ColourValue::Red);
		exampleViewport = mViewportLeft.get();
	}

	if (mViewportRight)
	{
		mViewportRight->setAutoUpdated(false);
		mViewportRight->setBackgroundColour(Ogre::ColourValue::Blue);
	}

	mCamera->setAspectRatio
	(
		Ogre::Real(exampleViewport->getActualWidth()) / Ogre::Real(exampleViewport->getActualHeight())
	);
}

CalibrationTool::~CalibrationTool()
{
	mKeyboard->setEventCallback(nullptr);
}

Space CalibrationTool::GetStageSpace() const
{
	return GetRoot()->GetSpace();
}

void CalibrationTool::Update()
{
	mKeyboard->capture();

	mArCameraSet->Update();

	if ((mCurrentState & State::Recording) == State::Recording)
	{
		RecordPoints();
		SetCurrentState(State::Finding);
	}

	if (mViewportMono)
	{
		mArCameraSet->PrepareForRendering(StereoChannel::Center);
		mViewportMono->update();
	}

	if (mViewportLeft)
	{
		mArCameraSet->PrepareForRendering(StereoChannel::Left);
		mViewportLeft->update();
	}

	if (mViewportRight)
	{
		mArCameraSet->PrepareForRendering(StereoChannel::Right);
		mViewportRight->update();
	}

	mWindow->swapBuffers();
}

quantity<si::frequency> CalibrationTool::GetAverageFramerate()
{
	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	return mWindow->getStatistics().avgFPS / si::seconds;
}

shared_ptr<TextCaret> CalibrationTool::ConsiderCaret
(
	TextFeatureBase *target,
	const vec<Length, 3> &relativePosition
)
{
	return nullptr;
}

void CalibrationTool::SetCurrentState(State state)
{
	const auto monoCamera = mArCameraSet->GetMonoCamera();
	const auto leftCamera = mArCameraSet->GetLeftCamera();
	const auto rightCamera = mArCameraSet->GetRightCamera();

	switch (state)
	{
		case State::NotFinding:
		case State::Finding:
		case State::Recording:
			if (mCurrentState == State::Testing)
			{
				if (monoCamera and !leftCamera and !rightCamera)
					monoCamera->SetProfile(CameraProfile());
			}
			break;
		case State::Testing:
			if (mCurrentState != State::Testing)
			{
				if (monoCamera and !leftCamera and !rightCamera)
					monoCamera->SetProfile(CameraProfile(path("ArCamera-Mono.xml")));
			}
			break;
	}

	mCurrentState = state;
}

bool CalibrationTool::FindChessboard(ArCamera &camera, cv::UMat &in, cv::UMat &out)
{
	// std::unordered_map<...>::operator[] inserts if not found.
	auto &foundChessboardCorners = mChessboardCorners[&camera];

	if (!foundChessboardCorners)
		foundChessboardCorners.emplace();

	if
	(
		((mCurrentState & State::Finding) == State::Finding) and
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
	const auto monoCamera = mArCameraSet->GetMonoCamera();
	const auto leftCamera = mArCameraSet->GetLeftCamera();
	const auto rightCamera = mArCameraSet->GetRightCamera();

	bool pointsRecorded = false;

	cout << endl;

	// Record
	if (leftCamera and rightCamera)
	{
		const auto &cornersLeftImg = mChessboardCorners[leftCamera];
		const auto &cornersRightImg = mChessboardCorners[rightCamera];

		if (cornersLeftImg and cornersRightImg)
		{
			mObjectPoints.push_back(ChessboardCornersObj);
			mImageLeftPoints.push_back(*cornersLeftImg);
			mImageRightPoints.push_back(*cornersRightImg);

			pointsRecorded = true;
		}
	}
	else if (monoCamera)
	{
		const auto &cornersImg = mChessboardCorners[monoCamera];

		if (cornersImg)
		{
			mObjectPoints.push_back(ChessboardCornersObj);
			mImageMonoPoints.push_back(*cornersImg);

			pointsRecorded = true;
		}
	}

	if (pointsRecorded)
	{
		cout << "POINTS RECORDED" << endl;
		
		if (leftCamera && rightCamera)
			CalibrateStereo();
		else if (monoCamera)
			CalibrateMono(monoCamera, mImageMonoPoints, path("ArCamera-Mono.xml"));
		else
			cout << "MISSING LEFT AND/OR RIGHT CAMERA" << endl;
	}
	else
		cout << "CHESSBOARD NOT FOUND IN ALL CAMERAS" << endl;

	cout << endl;
}

void CalibrationTool::CalibrateMono
(
	ArCamera *camera,
	const vector<vector<cv::Point2f>> &imagePoints,
	const path &calibrationFile
)
{
	cv::Matx33d cameraMatrix;
	cv::Mat distCoeffs;

	const cv::Size2i resolution
	(
		X(camera->GetResolution()),
		Y(camera->GetResolution())
	);

	double rms =
		cv::calibrateCamera
		(
			mObjectPoints,
			imagePoints,
			resolution,
			cameraMatrix,
			distCoeffs,
			cv::noArray(),
			cv::noArray(),
			cv::CALIB_RATIONAL_MODEL |
			cv::CALIB_THIN_PRISM_MODEL |
			cv::CALIB_TILTED_MODEL
		);

	cout << "RMS:        " << rms << endl;

	cv::FileStorage fs(calibrationFile.string(), cv::FileStorage::WRITE);

	fs << "framesCount" << int(imagePoints.size());

	CameraProfile
	(
		resolution,
		CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2,
		camera->GetInfo().GetOrientation(),
		cameraMatrix,
		distCoeffs
	).Save(fs, resolution, CameraProfile::CvDistortCoefSequence::K2P2K6S4Tau2);
	//fs << "cameraResolution" << resolution;
	//fs << "cameraMatrix" << cameraMatrix;
	//fs << "dist_coeffs" << distCoeffs;

	fs << "avg_reprojection_error" << rms;
	fs.release();
}

void CalibrationTool::CalibrateStereo()
{
	cv::Matx33d rotation;
	cv::Vec3d translation;
	cv::Matx33d essential;
	cv::Matx33d fundamental;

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

bool CalibrationTool::keyPressed(const OIS::KeyEvent &arg)
{
	switch (arg.key)
	{
		case OIS::KeyCode::KC_UP:
			SetCurrentState(State::NotFinding);
			cout << "not finding" << endl;
			break;
		case OIS::KeyCode::KC_DOWN:
			SetCurrentState(State::Finding);
			cout << "finding" << endl;
			break;
		case OIS::KeyCode::KC_T:
			SetCurrentState(State::Testing);
			cout << "testing (only meaningful for intrinsic single camera calibration)" << endl;
			break;
		case OIS::KeyCode::KC_SPACE:
		case OIS::KeyCode::KC_RETURN:
		case OIS::KeyCode::KC_NUMPADENTER:
			switch (mCurrentState)
			{
				case State::NotFinding:
					SetCurrentState(State::Finding);
					break;
				case State::Finding:
					SetCurrentState(State::Recording);
					break;
				case State::Recording:
				default:
					SetCurrentState(State::NotFinding);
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
*/
