#ifdef KROS_WITH_OPENVR

#include "OpenvrViewer.hpp"

#include <optional>

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreRenderTexture.h>
#include <OgreGLTextureCommon.h>
#include <OgreGL3PlusTexture.h>

#include <openvr.h>

#include <Kros/Utils/Geometry/Fov.hpp>
#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/XrUi/TextCaret.hpp>
#include <Kros/XrUi/Input/SkeletonOverlays/SkeletonOverlay.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Lighting/PointLight.hpp>
#include <Kros/XrUi/Scenes/Renderers/Renderer.hpp>

#include "Openvr/Convert.hpp"
#include "Openvr/OpenvrTrackedEntity.hpp"
#include "Openvr/OpenvrController.hpp"
#include "Openvr/OpenvrTrackingReference.hpp"

#include "Kros/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Media::Video;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::detail;
using namespace Kros::Sdk::Simulator::Viewers::Openvr;

namespace
{
	class ViewDetails
	{
		public:
			vr::EVREye OpenvrEye;
			std::unique_ptr<vr::Texture_t> OpenvrTexture;
			std::shared_ptr<Ogre::Texture> OgreTexture;
			RenderTargetHandle RenderTarget;
			std::shared_ptr<SpaceOrigin> SpaceOrigin;
			std::unique_ptr<View> View;

			ViewDetails(vr::Hmd_Eye eye);

			void Update(vr::IVRSystem *system, Space viewerSpace);
	};

	ViewDetails::ViewDetails(vr::Hmd_Eye eye) :
		OpenvrEye(eye),
		OpenvrTexture(new vr::Texture_t()),
		SpaceOrigin(make_shared<class SpaceOrigin>())
	{
	}

	void ViewDetails::Update(vr::IVRSystem *system, Space viewerSpace)
	{
		// Update Space
		SpaceOrigin->Update(move(viewerSpace), SpaceRelation::GetStaticRelation(ToXrPose(system->GetEyeToHeadTransform(OpenvrEye))));

		// Update FOV
		{
			float left, right, top, bottom;
			system->GetProjectionRaw(OpenvrEye, &left, &right, &top, &bottom);

			Fov fov;

			// OpenVR documentation is unclear what it means by "half-angle". If this is wrong, try doubling results of atan.
			// HACK: We have to negate Top and Bottom because Kros does not handle inverted FOVs yet.
			fov.Left = atan(left) * si::radians;
			fov.Right = atan(right) * si::radians;
			fov.Top = -atan(top) * si::radians;
			fov.Bottom = -atan(bottom) * si::radians;

			View->SetFov(fov);
		}
	}
}

class OpenvrViewer::Impl
{
	public:
		vr::IVRSystem *OpenvrSystem;
		vr::IVRCompositor *OpenvrCompositor;
		ViewDetails ViewLeft;
		ViewDetails ViewRight;

		Impl();
		~Impl();
};

OpenvrViewer::Impl::Impl() :
	ViewLeft(vr::Hmd_Eye::Eye_Left),
	ViewRight(vr::Hmd_Eye::Eye_Right)
{
	vr::HmdError openvrError = vr::HmdError::VRInitError_None;
	OpenvrSystem = vr::VR_Init(&openvrError, vr::VRApplication_Scene);

	if (openvrError != vr::VRInitError_None)
	{
		cout << "Openvr Init Error: " << string(vr::VR_GetVRInitErrorAsEnglishDescription(openvrError)) << endl;
		terminate();
	}

	OpenvrCompositor = vr::VRCompositor();

	if (!OpenvrCompositor)
	{
		cout << "Openvr Null Compositor" << endl;
		terminate();
	}
}

OpenvrViewer::Impl::~Impl()
{
	vr::VR_Shutdown();
	OpenvrSystem = nullptr;
}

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
}

OpenvrViewer::OpenvrViewer
(
	Ogre::RenderWindow *monoWindow,
	Earth *earth,
	optional<RlCameraSet> &&rlCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
	// TODO: Switch OpenVR Viewer to layer-based rendering and remove mArCamera* stuff.
	SimulatorViewer
	(
		"Openvr Simulator Viewer", earth, move(rlCameraSet),
		move(skeletonControllerFactory)
	),
	mImpl(make_unique<Impl>()),
	mWindow(monoWindow),
	mCompositor(make_unique<Compositor>()),
	mTrackedEntities(vr::k_unMaxTrackedDeviceCount)
{
	AddChild(make_unique<PointLight>());
	
	InitializeOpenvr();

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
}

vr::IVRSystem *OpenvrViewer::GetOpenvrSystem()
{
	return mImpl->OpenvrSystem;
}

void OpenvrViewer::InitializeOpenvr()
{
	// Lock Ogre.
	auto sceneNode = GetSceneNode();

	uint32_t width, height;
	mImpl->OpenvrSystem->GetRecommendedRenderTargetSize(&width, &height);

	mImpl->ViewLeft.View = AddView(StereoChannel::Left, mImpl->ViewLeft.SpaceOrigin);
	mImpl->ViewRight.View = AddView(StereoChannel::Right, mImpl->ViewLeft.SpaceOrigin);

	mImpl->ViewLeft.View->SetRecommendedImageResolution(width, height);
	mImpl->ViewRight.View->SetRecommendedImageResolution(width, height);

	mImpl->ViewLeft.OgreTexture = InitializeTexture(mImpl->ViewLeft.OpenvrTexture.get(), width, height);
	mImpl->ViewRight.OgreTexture = InitializeTexture(mImpl->ViewRight.OpenvrTexture.get(), width, height);

	const auto renderer = Renderer::GetInstance();

	mImpl->ViewLeft.RenderTarget = renderer->MakeRenderTarget(DynamicImageHandle(mImpl->ViewLeft.OgreTexture));
	mImpl->ViewRight.RenderTarget = renderer->MakeRenderTarget(DynamicImageHandle(mImpl->ViewRight.OgreTexture));

	mViewDebug = AddView(nullopt, mImpl->ViewRight.View->GetSpace());

	mWindow->setAutoUpdated(false);

	// HACK: Pretend memory managing mWindow is unnecessary.
	mCompositor->SetViewRenderTarget(mViewDebug.get(), shared_ptr<Ogre::RenderTarget>(mWindow, [](auto ptr) {}));
	mCompositor->SetViewRenderTarget(mImpl->ViewLeft.View.get(), mImpl->ViewLeft.RenderTarget, true);
	mCompositor->SetViewRenderTarget(mImpl->ViewRight.View.get(), mImpl->ViewRight.RenderTarget, true);

	OgreBites::WindowEventUtilities::addWindowEventListener(mWindow, this);
	windowResized(mWindow);

	// Initialize tracked devices.
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
		AddDevice(deviceIndex);
}

void OpenvrViewer::Update()
{
	array<vr::TrackedDevicePose_t, vr::k_unMaxTrackedDeviceCount> trackedDevicePoses;

	mImpl->OpenvrCompositor->WaitGetPoses(trackedDevicePoses.data(), trackedDevicePoses.size(), nullptr, 0);

	// Set Poses
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
	{
		const auto &pose = trackedDevicePoses[deviceIndex];

		if (pose.bPoseIsValid)
		{
			switch (mImpl->OpenvrSystem->GetTrackedDeviceClass(deviceIndex))
			{
				case vr::TrackedDeviceClass_Invalid:
					// Not a real device.
					break;
				case vr::TrackedDeviceClass_HMD:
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

	const auto viewerSpace = GetSpace();

	mImpl->ViewLeft.Update(mImpl->OpenvrSystem, viewerSpace);
	mImpl->ViewRight.Update(mImpl->OpenvrSystem, viewerSpace);

	if (mSkeletonController)
		mSkeletonController->Update();

	if (mCompositor)
		mCompositor->Render(Render());

	mImpl->OpenvrCompositor->Submit(vr::Eye_Left, mImpl->ViewLeft.OpenvrTexture.get());
	mImpl->OpenvrCompositor->Submit(vr::Eye_Right, mImpl->ViewRight.OpenvrTexture.get());

	// Handle Openvr Events
	vr::VREvent_t openvrEvent;
	while (mImpl->OpenvrSystem->PollNextEvent(&openvrEvent, sizeof(openvrEvent)))
		HandleOpenvrEvent(openvrEvent);

	optional<vec<Length, 3>> lastControllerPosition = nullopt;

	// Update Tracked Entities
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
	{
		switch (mImpl->OpenvrSystem->GetTrackedDeviceClass(deviceIndex))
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

	return mImpl->ViewRight.RenderTarget.GetOgre()->getStatistics().avgFPS / si::seconds;
}

void OpenvrViewer::AddDevice(uint32_t index)
{
	if (!mTrackedEntities[index])
	{
		switch (mImpl->OpenvrSystem->GetTrackedDeviceClass(index))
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

void OpenvrViewer::windowResized(Ogre::RenderWindow* rw)
{
	unsigned int width, height;
	int left, top;
	rw->getMetrics(width, height, left, top);

	const double aspectRatio = double(width)/double(height);
	const quantity<si::plane_angle> fovY(50 * degree::degrees);

	mViewDebug->SetFov(Utils::Geometry::Fov(2 * atan(tan(fovY/2) * aspectRatio), fovY));
	mViewDebug->SetRecommendedImageResolution(width, height);
}

#endif // #ifdef KROS_WITH_OPENVR
