#include "Viewer.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>

#include "XrUiSession.hpp"
#include "detail/OgreConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;

struct Viewer::ViewInfo
{
	detail::RenderSurface Surface;
	Ogre::Camera *Camera;
	Ogre::Viewport *Viewport;

	explicit ViewInfo(detail::RenderSurface surface, Ogre::Camera *camera, Ogre::Viewport *viewport) :
		Surface(move(surface)),
		Camera(camera),
		Viewport(viewport)
	{
	}
};

Viewer::Viewer() :
	Viewer("Viewer")
{
}

Viewer::Viewer(const utf8 &name) :
	Entity(name)
{
	auto sceneNode = GetSceneNode();
	mCameraNode = sceneNode->createChildSceneNode();
	mCameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);

	XrUiSession::GetInstance().mViewers.push_back(this);
}

Viewer::~Viewer()
{
	auto &viewers = XrUiSession::GetInstance().mViewers;

	for (auto itr = viewers.begin(); itr != viewers.end(); ++itr)
	{
		if (*itr == this)
		{
			viewers.erase(itr);

			// Iterators invalid, break.
			break;
		}
	}

	for (auto view : mViews)
		delete view;
}

void Viewer::LookAt(const vec<Length, 3> &absoluteTarget)
{
	auto relativeTarget = absoluteTarget - GetAbsolutePosition();

	// TODO: It would be nice if atan2 worked for quantities (which it should since atan2 sort of divides).
	const quat<double> quatZX = roty_quat(atan2(double(-Z(relativeTarget) / si::meters), double(-X(relativeTarget) / si::meters)));
	relativeTarget = quatZX * relativeTarget;
	const quat<double> quatYZ = rotx_quat(atan2(double(Y(relativeTarget) / si::meters), double(-Z(relativeTarget) / si::meters)));

	SetAbsoluteOrientation(quatYZ * quatZX);
}

const vector<const View *> &Viewer::GetViews() const
{
	return mViews;
}

namespace
{
	constexpr Ogre::Real NearClipDistance = 1.0/1024;
}

View *Viewer::AddView(optional<Video::StereoChannel> channel, Space space, detail::RenderSurface surface)
{
	size_t index = mViews.size();

	Ogre::RenderTarget *renderTarget = surface.GetOgre();
	renderTarget->setAutoUpdated(false);
	renderTarget->removeAllViewports();

	Ogre::Camera *camera = mCameraNode->getCreator()->createCamera("Camera"s + to_string(uintptr_t(this)) + "-" + to_string(index));
	mCameraNode->attachObject(camera);

	auto viewport = renderTarget->addViewport(camera);
	viewport->setClearEveryFrame(true);
	viewport->setBackgroundColour(Ogre::ColourValue::Black);
	viewport->setOverlaysEnabled(false);

	camera->setProjectionType(Ogre::ProjectionType::PT_PERSPECTIVE);
	camera->setNearClipDistance(NearClipDistance);
	camera->setAspectRatio(Ogre::Real(viewport->getActualWidth()) / Ogre::Real(viewport->getActualHeight()));

	auto view = new View(this, channel, move(space));
	mViews.push_back(view);
	mViewInfos.emplace_back(move(surface), camera, viewport);

	if (channel)
		mViewIndexesByChannel.emplace(*channel, index);

	return view;
}

void Viewer::Render()
{
	for (size_t i = 0; i < mViews.size(); ++i)
	{
		auto &view = *mViews[i];
		Ogre::RenderTarget *renderTarget = mViewInfos[i].Surface.GetOgre();
		Ogre::Camera *camera = mViewInfos[i].Camera;
		Ogre::Viewport *viewport = mViewInfos[i].Viewport;

		const auto fov = view.GetFov();
		
		camera->setFrustumExtents
		(
			NearClipDistance * tan(fov.Left),
			NearClipDistance * tan(fov.Right),
			NearClipDistance * tan(fov.Up),
			NearClipDistance * tan(fov.Down)
		);

		if (const auto viewPoseOpt = view.GetSpace().GetRelationPose(GetSpace()))
		{
			const auto viewPose = *viewPoseOpt;
			
			//camera->setPosition(ToOgre(pose.Position));
			//camera->setOrientation(ToOgre(pose.Orientation));
			camera->setCustomViewMatrix(true, ToOgreAffine(GetPose().OffsetBy(viewPose)).inverse());

			renderTarget->update(true);
		}
		else
			viewport->clear();
	}
}
