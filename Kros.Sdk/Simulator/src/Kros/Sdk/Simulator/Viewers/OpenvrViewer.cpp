#ifdef KROS_WITH_OPENVR

#include "OpenvrViewer.hpp"

#include <optional>

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>
#include <OgreTextureManager.h>
#include <OgreRenderTexture.h>
#include <OgreGLTextureCommon.h>
#include <OgreGL3PlusTexture.h>

#include <openvr.h>

#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/XrUi/Light.hpp>
#include <Kros/XrUi/TextCaret.hpp>
#include <Kros/XrUi/Input/SkeletonOverlays/SkeletonOverlay.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/Metric.hpp>

#include "Openvr/Convert.hpp"
#include "Openvr/OpenvrTrackedEntity.hpp"
#include "Openvr/OpenvrController.hpp"
#include "Openvr/OpenvrTrackingReference.hpp"

#include "Kros/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Kros/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::detail;
using namespace Kros::Sdk::Simulator::Viewers::Openvr;

namespace
{
	Ogre::TexturePtr InitializeTexture(vr::Texture_t *openvrTexture, uint32_t width, uint32_t height)
	{
		Ogre::TexturePtr ogreTexture =
			Ogre::TextureManager::getSingleton()
				.createManual
				(
					"OpenvrEye" + to_string(uint64_t(openvrTexture)),
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
					Ogre::TEX_TYPE_2D,
					width, height, 0,
					Ogre::PF_R8G8B8A8,
					Ogre::TU_RENDERTARGET
				);

		if (auto ogreGlTexture = dynamic_cast<Ogre::GL3PlusTexture*>(ogreTexture.get()))
		{
			auto id = ogreGlTexture->getGLID();

			openvrTexture->handle = reinterpret_cast<void*>(id);
			openvrTexture->eType = vr::TextureType_OpenGL;
			openvrTexture->eColorSpace = vr::ColorSpace_Gamma;
		}
		else
		{
			cout << "Ogre not using OpenGL!" << endl;
			terminate();
		}

		// TODO: else if GL compatibility.

		return ogreTexture;
	}

	constexpr Ogre::Real NearClipDistance = 0.001;

	Ogre::Viewport *InitializeEye(Ogre::SceneNode &cameraNode, Ogre::RenderTarget &renderTarget, Ogre::Camera **camera)
	{
		*camera = cameraNode.getCreator()->createCamera("Camera"s + to_string(uint64_t(camera)));
		cameraNode.attachObject(*camera);

		renderTarget.removeAllViewports();

		Ogre::Viewport *viewport = renderTarget.addViewport(*camera);
		viewport->setClearEveryFrame(true);
		viewport->setBackgroundColour(Ogre::ColourValue::Black);
		viewport->setOverlaysEnabled(false);

		(*camera)->setNearClipDistance(NearClipDistance);
		(*camera)->setAspectRatio(Ogre::Real(viewport->getActualWidth()) / Ogre::Real(viewport->getActualHeight()));

		return viewport;
	}
}

OpenvrViewer::OpenvrViewer
(
	Ogre::RenderWindow *monoWindow,
	Earth *earth,
	unique_ptr<ArCameraSet> arCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
	// TODO: Switch OpenVR Viewer to layer-based rendering and remove mArCamera* stuff.
	SimulatorViewer
	(
		"Openvr Simulator Viewer", earth, nullopt,
		move(skeletonControllerFactory)
	),
	mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mOpenvrTextureLeft(new vr::Texture_t()),
	mOpenvrTextureRight(new vr::Texture_t()),
	mCameraMono(nullptr),
	mCameraLeft(nullptr),
	mCameraRight(nullptr),
	mViewportLeft(nullptr),
	mViewportRight(nullptr),
	mTrackedEntities(vr::k_unMaxTrackedDeviceCount)
{
	AddChild(make_unique<Light>());
	
	vr::HmdError openvrError = vr::HmdError::VRInitError_None;
	mOpenvrSystem = vr::VR_Init(&openvrError, vr::VRApplication_Scene);

	if (openvrError != vr::VRInitError_None)
	{
		cout << "Openvr Init Error: " << string(vr::VR_GetVRInitErrorAsEnglishDescription(openvrError)) << endl;
		terminate();
	}

	mOpenvrCompositor = vr::VRCompositor();

	if (!mOpenvrCompositor)
	{
		cout << "Openvr Null Compositor" << endl;
		terminate();
	}

	uint32_t width, height;
	mOpenvrSystem->GetRecommendedRenderTargetSize(&width, &height);

	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	mOgreTextureLeft = InitializeTexture(mOpenvrTextureLeft.get(), width, height);
	mOgreTextureRight = InitializeTexture(mOpenvrTextureRight.get(), width, height);

	mRenderTargetMono = monoWindow;
	mRenderTargetLeft = mOgreTextureLeft->getBuffer()->getRenderTarget();
	mRenderTargetRight = mOgreTextureRight->getBuffer()->getRenderTarget();
	mRenderTargetMono->setAutoUpdated(false);
	mRenderTargetLeft->setAutoUpdated(false);
	mRenderTargetRight->setAutoUpdated(false);

	// Initialize tracked devices.
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
		AddDevice(deviceIndex);

	InitializeOgre();

	//if (remoteSkeletonAuthority)
	//	mSkeletonController = CreateSkeletonController(*remoteSkeletonAuthority);

	if (mSkeletonController)
	{
		mSkeletonController->SetOrigin(GetSpace().OffsetBy(Pose(0*m, 0*m, 0*m, rotx_quat(-quarter_tau) * roty_quat(half_tau))));
		//mSkeletonController->SetOrigin(GetSpace().OffsetBy(Pose(0.0*m, 0.0*m, -0.5*Human::ThumbTipReach::cRoughAvg, rotx_quat(-quarter_tau) * roty_quat(half_tau))));
		AddChild(make_unique<SkeletonOverlay>(&mSkeletonController->GetSkeleton()));
		mHandGestures = make_unique<HandGestureController>(this, &mSkeletonController->GetSkeleton());
	}
}

OpenvrViewer::~OpenvrViewer()
{
	vr::VR_Shutdown();
	mOpenvrSystem = nullptr;
}

void OpenvrViewer::InitializeOgre()
{
	// TODO: Lock access to Ogre Viewports and Cameras.

	auto sceneNode = GetSceneNode();
	auto cameraNode = sceneNode->createChildSceneNode();
	cameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);

	mViewportMono = unique_ptr<Ogre::Viewport>(InitializeEye(*cameraNode, *mRenderTargetMono, &mCameraMono));
	mViewportLeft = InitializeEye(*cameraNode, *mRenderTargetLeft, &mCameraLeft);
	mViewportRight = InitializeEye(*cameraNode, *mRenderTargetRight, &mCameraRight);

	mCameraLeft->enableReflection(Ogre::Plane(Ogre::Vector3(0, 1, 0), 0));
	mCameraRight->enableReflection(Ogre::Plane(Ogre::Vector3(0, 1, 0), 0));
}

void OpenvrViewer::Render(StereoChannel stereoChannel)
{
	if (mArCameraSet)
		mArCameraSet->PrepareForRendering(stereoChannel);

	switch (stereoChannel)
	{
		case StereoChannel::Center:
			mRenderTargetMono->update(true);
			break;
		case StereoChannel::Left:
			mRenderTargetLeft->update(true);
			break;
		case StereoChannel::Right:
			mRenderTargetRight->update(true);
			break;
	}
}

void OpenvrViewer::Update()
{
	array<vr::TrackedDevicePose_t, vr::k_unMaxTrackedDeviceCount> trackedDevicePoses;

	mOpenvrCompositor->WaitGetPoses(trackedDevicePoses.data(), trackedDevicePoses.size(), nullptr, 0);

	auto viewMono = Ogre::Affine3::IDENTITY;

	// Set Poses
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
	{
		const auto &pose = trackedDevicePoses[deviceIndex];

		if (pose.bPoseIsValid)
		{
			switch (mOpenvrSystem->GetTrackedDeviceClass(deviceIndex))
			{
				case vr::TrackedDeviceClass_Invalid:
					// Not a real device.
					break;
				case vr::TrackedDeviceClass_HMD:
					viewMono = ToOgre(pose.mDeviceToAbsoluteTracking).inverse();
					SetPose(ToXrPose(pose.mDeviceToAbsoluteTracking));
					break;
				case vr::TrackedDeviceClass_Controller:
				case vr::TrackedDeviceClass_GenericTracker:
				case vr::TrackedDeviceClass_TrackingReference:
					if (const auto trackedEntity = mTrackedEntities[deviceIndex].get())
						trackedEntity->SetPose(ToXrPose(pose.mDeviceToAbsoluteTracking).RelativeTo(GetPose()));
					break;
				case vr::TrackedDeviceClass_DisplayRedirect:
					break;
			}
		}
	}

	const auto mirror = Ogre::Affine3::getScale(1, -1, 1);

	const auto viewLeft = mirror * ToOgre(mOpenvrSystem->GetEyeToHeadTransform(vr::Eye_Left)).inverse() * viewMono;
	const auto viewRight = mirror * ToOgre(mOpenvrSystem->GetEyeToHeadTransform(vr::Eye_Right)).inverse() * viewMono;
	mCameraMono->setCustomViewMatrix(true, viewMono);
	//mCameraMono->setCustomViewMatrix(true, viewRight);
	mCameraLeft->setCustomViewMatrix(true, viewLeft);
	mCameraRight->setCustomViewMatrix(true, viewRight);

	// TODO: Use GetProjectionRaw instead of GetProjectionMatrix.

	//auto projectionMono = Ogre::Matrix4::IDENTITY;
	auto projectionLeft =
		ToOgre
		(
			mOpenvrSystem->GetProjectionMatrix
			(
				vr::Eye_Left,
				mCameraLeft->getNearClipDistance(),
				mCameraLeft->getFarClipDistance()
			)
		);
	auto projectionRight =
		ToOgre
		(
			mOpenvrSystem->GetProjectionMatrix
			(
				vr::Eye_Right,
				mCameraRight->getNearClipDistance(),
				mCameraRight->getFarClipDistance()
			)
		);
	//mCameraMono->setCustomProjectionMatrix(true, projectionMono);
	//mCameraMono->setCustomProjectionMatrix(true, projectionRight);
	mCameraMono->setFOVy(Ogre::Degree(90));
	mCameraLeft->setCustomProjectionMatrix(true, projectionLeft);
	mCameraRight->setCustomProjectionMatrix(true, projectionRight);

	if (mArCameraSet)
		mArCameraSet->Update();

	if (mSkeletonController)
		mSkeletonController->Update();

	Render(StereoChannel::Center);
	Render(StereoChannel::Left);
	Render(StereoChannel::Right);
	// TODO: Set ArCameraSet Invisible

	mOpenvrCompositor->Submit(vr::Eye_Left, mOpenvrTextureLeft.get());
	mOpenvrCompositor->Submit(vr::Eye_Right, mOpenvrTextureRight.get());

	// Handle Openvr Events
	vr::VREvent_t openvrEvent;
	while (mOpenvrSystem->PollNextEvent(&openvrEvent, sizeof(openvrEvent)))
		HandleOpenvrEvent(openvrEvent);

	optional<vec<Length, 3>> lastControllerPosition = nullopt;

	// Update Tracked Entities
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
	{
		switch (mOpenvrSystem->GetTrackedDeviceClass(deviceIndex))
		{
			case vr::TrackedDeviceClass_Invalid:
				// Not a real device.
				break;
			case vr::TrackedDeviceClass_HMD:
				break;
			case vr::TrackedDeviceClass_Controller:
				if (const auto trackedEntity = static_cast<OpenvrController*>(mTrackedEntities[deviceIndex].get()))
				{
					trackedEntity->Update();
					if (lastControllerPosition)
					{
						//double distance = mag(trackedEntity->GetPosition() - *lastControllerPosition);
						//trackedEntity->GetDebugLabel()->SetValue("Distance: " + std::to_string(distance*100) + "cm");
					}
					else
					{
						lastControllerPosition = trackedEntity->GetPosition();
						//trackedEntity->GetDebugLabel()->SetValue(u8"Kros XR ÿΔא");
					}
				}
				break;
			case vr::TrackedDeviceClass_GenericTracker:
				if (const auto trackedEntity = mTrackedEntities[deviceIndex].get())
					trackedEntity->Update();
				break;
			default:
				break;
		}
	}

	if (mHandGestures)
		mHandGestures->InjectInto(GetRoot());
}

OpenvrViewer::Frequency OpenvrViewer::GetAverageFramerate()
{
	// Lock Ogre
	const auto sceneNode = GetSceneNode();

	return mRenderTargetRight->getStatistics().avgFPS / si::seconds;
}

OpenvrViewer::Frequency OpenvrViewer::GetArPossibleFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetPossibleFramerate();
	else
		return Frequency::from_value(0);
}

OpenvrViewer::Frequency OpenvrViewer::GetArActualFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetActualFramerate();
	else
		return Frequency::from_value(0);
}

OpenvrViewer::Duration OpenvrViewer::GetArLatency()
{
	if (mArCameraSet)
		return mArCameraSet->GetLatency();
	else
		return Duration::from_value(numeric_limits<double>::infinity());
}

void OpenvrViewer::AddDevice(uint32_t index)
{
	if (!mTrackedEntities[index])
	{
		switch (mOpenvrSystem->GetTrackedDeviceClass(index))
		{
			case vr::TrackedDeviceClass_Invalid:
				break;
			case vr::TrackedDeviceClass_HMD:
				// TODO: ?
				break;
			case vr::TrackedDeviceClass_Controller:
				mTrackedEntities[index] = AddChildUnowned(unique_ptr<OpenvrController>(new OpenvrController(this, index)));
				break;
			case vr::TrackedDeviceClass_GenericTracker:
				mTrackedEntities[index] = AddChildUnowned(unique_ptr<OpenvrTrackedEntity>(new OpenvrTrackedEntity(this, index)));
				break;
			case vr::TrackedDeviceClass_TrackingReference:
				mTrackedEntities[index] = AddChildUnowned(unique_ptr<OpenvrTrackingReference>(new OpenvrTrackingReference(this, index)));
				break;
			case vr::TrackedDeviceClass_DisplayRedirect:
				// TODO: ?
				break;
		}
	}
}

void OpenvrViewer::HandleOpenvrEvent(const vr::VREvent_t &event)
{
	auto deviceIndex = event.trackedDeviceIndex;

	switch (vr::EVREventType(event.eventType))
	{
		case vr::VREvent_TrackedDeviceActivated:
			AddDevice(deviceIndex);
			break;
		case vr::VREvent_TrackedDeviceDeactivated:
			RemoveChild(exchange(mTrackedEntities[deviceIndex], nullptr));
			break;
		case vr::VREvent_ButtonPress:
		case vr::VREvent_ButtonUnpress:
		case vr::VREvent_ButtonTouch:
		case vr::VREvent_ButtonUntouch:
		{
			const auto controller = static_cast<OpenvrController*>(mTrackedEntities[deviceIndex].get());

			if (controller)
				controller->HandleOpenvrEvent(event.eventType, event.data.controller);
		}
			break;
		// TODO: vr::VREvent_HideRenderModels and vr::VREvent_ShowRenderModels
	}
}

#endif // #ifdef KROS_WITH_OPENVR
