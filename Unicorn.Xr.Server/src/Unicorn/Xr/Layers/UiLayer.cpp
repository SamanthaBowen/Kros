#include "UiLayer.hpp"

#include <OgreCamera.h>
#include <OgreSceneManager.h>
#include <OgreViewport.h>

#include "../detail/OgreConvert.hpp"

using namespace std;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Layers;

struct UiLayer::ViewInfo
{
	Ogre::Camera *Camera;
	Ogre::Viewport *Viewport;

	explicit ViewInfo(Ogre::Camera *camera, Ogre::Viewport *viewport) :
		Camera(camera),
		Viewport(viewport)
	{
	}

	~ViewInfo()
	{
		delete Viewport;
		delete Camera;
	}
};

namespace
{
	constexpr Ogre::Real NearClipDistance = 1.0/1024;
}

UiLayer::UiLayer()
{
}

UiLayer::~UiLayer()
{
}

void UiLayer::HandleViewAdded(const View *view)
{
	auto viewer = view->GetViewer();

	Ogre::RenderTarget *renderTarget = view->GetSurface().GetOgre();
	renderTarget->setAutoUpdated(false);
	renderTarget->removeAllViewports();

	Ogre::Camera *camera = viewer->mCameraNode->getCreator()->createCamera("Camera"s + to_string(uintptr_t(view)));
	viewer->mCameraNode->attachObject(camera);

	auto viewport = renderTarget->addViewport(camera);
	viewport->setClearEveryFrame(true);
	viewport->setBackgroundColour(Ogre::ColourValue::Black);
	viewport->setOverlaysEnabled(false);

	camera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	camera->setNearClipDistance(NearClipDistance);
	camera->setAspectRatio(Ogre::Real(viewport->getActualWidth()) / Ogre::Real(viewport->getActualHeight()));

	mViewInfos.emplace(std::piecewise_construct, make_tuple(view), make_tuple(camera, viewport));
}

void UiLayer::HandleViewRemoved(const View *view)
{
	mViewInfos.erase(view);
}

void UiLayer::Render(const View *view)
{
	Ogre::RenderTarget *renderTarget = view->GetSurface().GetOgre();
	const auto viewer = view->GetViewer();
	Ogre::Camera *camera = mViewInfos.at(view).Camera;
	Ogre::Viewport *viewport = mViewInfos.at(view).Viewport;

	const auto fov = view->GetFov();
	
	camera->setFrustumExtents
	(
		NearClipDistance * tan(fov.Left),
		NearClipDistance * tan(fov.Right),
		NearClipDistance * tan(fov.Up),
		NearClipDistance * tan(fov.Down)
	);

	if (const auto viewPoseOpt = view->GetSpace().GetRelationPose(viewer->GetSpace()))
	{
		const auto viewPose = *viewPoseOpt;

		// TODO: The choice to use the Viewer pose relative to its parent is questionable.
		//camera->setPosition(ToOgre(pose.Position));
		//camera->setOrientation(ToOgre(pose.Orientation));
		camera->setCustomViewMatrix(true, ToOgreAffine(viewer->GetPose().OffsetBy(viewPose)).inverse());

		viewport->update();
	}
	else
		viewport->clear();
}
