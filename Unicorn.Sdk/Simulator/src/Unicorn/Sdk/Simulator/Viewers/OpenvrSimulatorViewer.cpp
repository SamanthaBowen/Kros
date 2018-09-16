#include "OpenvrSimulatorViewer.hpp"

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

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>

#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>

#include <Unicorn/Xr/Widgets/TextCaret.hpp>

#include "Unicorn/Xr/Tests/TestEntity.hpp"

#include "Openvr/Convert.hpp"
#include "Openvr/OpenvrTrackedEntity.hpp"
#include "Openvr/OpenvrController.hpp"
#include "Openvr/OpenvrTrackingReference.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Tests;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

static Ogre::TexturePtr InitializeTexture(vr::Texture_t *openvrTexture, uint32_t width, uint32_t height)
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

static Ogre::Viewport *InitializeEye(Ogre::SceneNode &cameraNode, Ogre::RenderTarget &renderTarget, Ogre::Camera **camera)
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

OpenvrSimulatorViewer::OpenvrSimulatorViewer(Ogre::RenderWindow *monoWindow, const shared_ptr<Earth> &earth) :
	mOpenvrTextureLeft(new vr::Texture_t()),
	mOpenvrTextureRight(new vr::Texture_t()),
	mCameraMono(nullptr),
	mCameraLeft(nullptr),
	mCameraRight(nullptr),
	mViewportLeft(nullptr),
	mViewportRight(nullptr),
	mTrackedEntities(vr::k_unMaxTrackedDeviceCount, nullptr)
{
	// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
	const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);
	// Starbucks across from Nintendo NY (28 W 48th St, New York, NY 10036)
	const auto geoNyStarbucks = Wgs(40.757696*degree::degrees, -73.979684*degree::degrees);

	const auto fixedOrigin = make_shared<FixedMeasurer>(Status(geoNyNintendo));
	mGeolocationMeasurer = make_shared<TrackedEntityMeasurer>(fixedOrigin, yield_shared(this));

	//earth->AddLandmark(yield_shared(new TestEntity()), geoNyNintendo);
	earth->AddLandmark(yield_shared(new TestEntity()), geoNyStarbucks);

	AddChild(yield_shared(new EarthView(earth, mGeolocationMeasurer)));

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
	mRenderTargetLeft->setAutoUpdated(false);
	mRenderTargetRight->setAutoUpdated(false);

	// Initialize tracked devices.
	for (unsigned int deviceIndex = 0; deviceIndex < vr::k_unMaxTrackedDeviceCount; ++deviceIndex)
		AddDevice(deviceIndex);

	InitializeOgre();
}

OpenvrSimulatorViewer::~OpenvrSimulatorViewer()
{
	vr::VR_Shutdown();
	mOpenvrSystem = nullptr;
}

void OpenvrSimulatorViewer::InitializeOgre()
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

void OpenvrSimulatorViewer::Update()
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
				{
					auto ogrePose = ToOgre(pose.mDeviceToAbsoluteTracking);
					viewMono = ogrePose.inverse();

					SetPose(ToXrPose(ogrePose));
				}
					break;
				case vr::TrackedDeviceClass_Controller:
				case vr::TrackedDeviceClass_GenericTracker:
				case vr::TrackedDeviceClass_TrackingReference:
					if (auto trackedEntity = mTrackedEntities[deviceIndex])
						trackedEntity->SetPose(ToXrPose(pose.mDeviceToAbsoluteTracking).RelativeTo(GetPose()));
					break;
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
	mCameraLeft->setCustomViewMatrix(true, viewLeft);
	mCameraRight->setCustomViewMatrix(true, viewRight);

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
	mCameraLeft->setCustomProjectionMatrix(true, projectionLeft);
	mCameraRight->setCustomProjectionMatrix(true, projectionRight);

	mRenderTargetMono->update(true);
	mRenderTargetLeft->update(true);
	mRenderTargetRight->update(true);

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
				if (auto trackedEntity = static_pointer_cast<OpenvrController>(mTrackedEntities[deviceIndex]))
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
						//trackedEntity->GetDebugLabel()->SetValue(u8"Unicorn XR ÿΔא");
					}
				}
				break;
			case vr::TrackedDeviceClass_GenericTracker:
				if (auto trackedEntity = mTrackedEntities[deviceIndex])
					trackedEntity->Update();
				break;
			default:
				break;
		}
	}
}

double OpenvrSimulatorViewer::GetAverageFps()
{
	// Lock Ogre
	const auto sceneNode = GetSceneNode();

	return mRenderTargetMono->getStatistics().avgFPS;
}

shared_ptr<TextCaret> OpenvrSimulatorViewer::ConsiderCaret
(
	const shared_ptr<TextFeatureBase> &target,
	const vec<Length, 3> &relativePosition
)
{
	if (mXrCaret)
	{
		mXrCaret->StopAttachedSelection();
		mXrCaret->RemoveSelf();
	}

	mXrCaret =
		yield_shared
		(
			new TextCaret
			(
				static_pointer_cast<Viewer>(shared_from_this()),
				target, relativePosition
			)
		);

	if (mXrTextController)
		mXrTextController->SetCaret(mXrCaret);

	return mXrCaret;
}

shared_ptr<Measurer> OpenvrSimulatorViewer::GetGeolocationMeasurer()
{
	return mGeolocationMeasurer;
}

void OpenvrSimulatorViewer::AddDevice(uint32_t index)
{
	if (!mTrackedEntities[index])
	{
		auto thisSp = static_pointer_cast<OpenvrSimulatorViewer>(shared_from_this());

		switch (mOpenvrSystem->GetTrackedDeviceClass(index))
		{
			case vr::TrackedDeviceClass_Invalid:
				break;
			case vr::TrackedDeviceClass_HMD:
				// TODO: ?
				break;
			case vr::TrackedDeviceClass_Controller:
				mTrackedEntities[index] = AddChild(yield_shared(new OpenvrController(thisSp, index)));
				break;
			case vr::TrackedDeviceClass_GenericTracker:
				mTrackedEntities[index] = AddChild(yield_shared(new OpenvrTrackedEntity(thisSp, index)));
				break;
			case vr::TrackedDeviceClass_TrackingReference:
				mTrackedEntities[index] = AddChild(yield_shared(new OpenvrTrackingReference(thisSp, index)));
				break;
			case vr::TrackedDeviceClass_DisplayRedirect:
				// TODO: ?
				break;
		}
	}
}

void OpenvrSimulatorViewer::HandleOpenvrEvent(const vr::VREvent_t &event)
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
			auto controller = static_pointer_cast<OpenvrController>(mTrackedEntities[deviceIndex]);

			if (controller)
				controller->HandleOpenvrEvent(event.eventType, event.data.controller);
		}
			break;
		// TODO: vr::VREvent_HideRenderModels and vr::VREvent_ShowRenderModels
	}
}
