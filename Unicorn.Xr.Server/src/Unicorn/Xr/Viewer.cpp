#include "Viewer.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>

#include "Layer.hpp"
#include "XrUiSession.hpp"
#include "detail/OgreConvert.hpp"
#include "Layers/UiLayer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Layers;

struct Viewer::ViewInfo
{
	Ogre::Camera *Camera;
	Ogre::Viewport *Viewport;

	explicit ViewInfo(Ogre::Camera *camera, Ogre::Viewport *viewport) :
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

	shared_ptr<Layer> layer = make_shared<UiLayer>();
	AddLayer(move(layer));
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

void Viewer::AddLayer(shared_ptr<Layer> layer)
{
	const auto layerPtr = layer.get();

	mLayers.push_back(move(layer));
	layerPtr->HandleViewerAdded(this);
}

View *Viewer::AddView(optional<Video::StereoChannel> channel, Space space, detail::RenderSurface surface)
{
	size_t index = mViews.size();

	auto view = new View(this, channel, move(space), move(surface));
	mViews.push_back(view);

	if (channel)
		mViewIndexesByChannel.emplace(*channel, index);

	mViewAdded(view);

	return view;
}

void Viewer::Render()
{
	for (const auto &layer : mLayers)
	{
		for (size_t i = 0; i < mViews.size(); ++i)
			layer->Render(mViews[i]);
	}

	for (const auto &view : mViews)
		view->GetSurface().GetOgre()->swapBuffers();
}
