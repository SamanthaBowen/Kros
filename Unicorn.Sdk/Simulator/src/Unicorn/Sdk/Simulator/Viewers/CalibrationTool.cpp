#include "CalibrationTool.hpp"

#include <OgreCamera.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreRenderWindow.h>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Viewers;

CalibrationTool::CalibrationTool
(
	Ogre::RenderWindow *window,
	unique_ptr<ArCameraSet> arCameraSet
) :
	mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mWindow(window),
	mCamera(GetSceneNode()->getCreator()->createCamera("Camera"))
{
	if (mArCameraSet)
		mArCameraSet->SetFindsChessboard(true);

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

void CalibrationTool::Update()
{
	mArCameraSet->Update();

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
