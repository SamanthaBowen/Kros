#include "OpenxrViewer.hpp"

#include <boost/qvm/vec_operations.hpp>

#include <openxr/openxr.h>
#include <OgreRenderWindow.h>

#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/XrUi/Light.hpp>
#include <Kros/XrUi/Input/SkeletonOverlays/SkeletonOverlay.hpp>
#include <Kros/XrUi/Reference/Metric.hpp>

#include <GL/glcorearb.h>
#include <GL/glx.h>
#include <X11/Xlib.h>
//#include <EGL/egl.h>
#define XR_USE_GRAPHICS_API_OPENGL
#define XR_USE_PLATFORM_XLIB
//#define XR_USE_PLATFORM_EGL
#include <openxr/openxr_platform.h>

// HACK: Prevent compile error in OpenCV caused by macro definition in X11.
#undef Complex

#include <OgreCamera.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTextureManager.h>
#include <OgreViewport.h>
#include <OgreGL3PlusTexture.h>
#include <OgreGLContext.h>
#include <GLX/OgreGLXContext.h>
#include <GLX/OgreGLXWindow.h>

#include "Kros/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

#include "ArCameraSet.hpp"
#include "detail/HandGestureController.hpp"
#include "detail/OgreConvert.hpp"
#include "detail/Xr/ApiLayer.hpp"
#include "detail/Xr/Instance.hpp"
#include "detail/Xr/OpenglImage.hpp"
#include "detail/Xr/CompositionLayers/ProjectionCompositionLayer.hpp"
#include "detail/Xr/Events/EventsLostEvent.hpp"
#include "detail/Xr/Events/SessionStateChangedEvent.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::Media;

using Kros::XrUi::Light;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Reference;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;
using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::detail;

namespace
{
	class ViewDetails
	{
		public:
			Xr::Swapchain Swapchain;
			vec<uint32_t, 2> ImageSize;
			shared_ptr<Ogre::GL3PlusTexture> Texture;
			Ogre::RenderTarget *RenderTarget;
			vector<Xr::OpenglImage> Images;
			
			ViewDetails
			(
				unique_ptr<View> viewerView,
				shared_ptr<SpaceOrigin> spaceOrigin,
				Xr::Swapchain swapchain,
				const Xr::SwapchainCreateInfo &swapchainInfo, Ogre::SceneNode *cameraNode,
				Ogre::RenderWindow *ogreWindow
			);

			const View *GetViewerView() const;
			optional<Video::StereoChannel> GetStereoChannel() const;

			void Update(Space viewerSpace, const Xr::View &view);
		private:
			unique_ptr<View> mViewerView;
			shared_ptr<SpaceOrigin> mSpaceOrigin;

			inline uint64_t GetId()
			{
				return uint64_t((XrSwapchain)(Swapchain));
			}
	};

	inline ViewDetails::ViewDetails
	(
		unique_ptr<View> viewerView,
		shared_ptr<SpaceOrigin> spaceOrigin,
		Xr::Swapchain swapchainMoved, const Xr::SwapchainCreateInfo &swapchainInfo, Ogre::SceneNode *cameraNode,
		Ogre::RenderWindow *ogreWindow
	) :
		Swapchain(move(swapchainMoved)),
		mViewerView(move(viewerView)),
		mSpaceOrigin(move(spaceOrigin))
	{
		// Setup Ogre Render Texture
		{
			ImageSize = swapchainInfo.GetSize();
			
			const auto width = X(ImageSize);
			const auto height = Y(ImageSize);
			const auto depth = swapchainInfo.GetArraySize();
			
			const auto numMipmaps = swapchainInfo.GetMipCount();
			const auto formatOxr = Xr::OpenglImageFormat(swapchainInfo.GetFormat());
			Ogre::PixelFormat formatOgre;
			
			switch (formatOxr)
			{
				case Xr::OpenglImageFormat::Rgba8:
					formatOgre = Ogre::PixelFormat::PF_R8G8B8A8;
					break;
				default:
					throw logic_error("Internal Kros Error: Kros does not support pixel format used by OpenXR.");
					break;
			}
			
			Ogre::TexturePtr ogreTexture =
				Ogre::TextureManager::getSingleton()
					.createManual
					(
						"OpenxrView" + to_string(GetId()),
						Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
						Ogre::TEX_TYPE_2D,
						width, height, depth, numMipmaps,
						formatOgre,
						Ogre::TU_RENDERTARGET
					);

			if (auto ogreGlTexture = dynamic_pointer_cast<Ogre::GL3PlusTexture>(ogreTexture))
				Texture = move(ogreGlTexture);
			else
				throw logic_error("Ogre not using OpenGL 3+!");
			// TODO: else if GL compatibility.
		}
		
		RenderTarget = Texture->getBuffer()->getRenderTarget();
		//RenderTarget = ogreWindow;
		RenderTarget->setAutoUpdated(false);
		RenderTarget->removeAllViewports();
	}

	inline const View *ViewDetails::GetViewerView() const
	{
		return mViewerView.get();
	}

	inline optional<Video::StereoChannel> ViewDetails::GetStereoChannel() const
	{
		return mViewerView->GetChannel();
	}

	inline void ViewDetails::Update(Space viewerSpace, const Xr::View &view)
	{
		mSpaceOrigin->Update(viewerSpace, SpaceRelation::GetStaticRelation(view.GetPosition(), view.GetOrientation()));
		mViewerView->SetFov(view.GetFov());
	}
}

struct OpenxrViewer::Impl
{
	Xr::Instance Instance;
	Xr::ViewConfigurationType ViewConfigurationType;
	Xr::Session Session;
	Xr::SessionState SessionState;
	Xr::Space ViewSpace;
	std::optional<Xr::Space> StageSpace;
	vector<ViewDetails> Views;
	Xr::EnvironmentBlendMode EnvironmentBlendMode;
	
	inline Impl() :
		SessionState(XR_SESSION_STATE_UNKNOWN)
	{
	}
};

OpenxrViewer::OpenxrViewer
(
	Ogre::RenderWindow *monoWindow,
	Earth *earth,
	optional<RlCameraSet> &&rlCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
	SimulatorViewer
	(
		"OpenXR Simulator Viewer", earth, move(rlCameraSet),
		move(skeletonControllerFactory)
	),
	//mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mImpl(make_unique<Impl>()),
	mCompositor(make_unique<Compositor>()),
	mWindow(monoWindow),
	mStationOrbitAnchor(nullptr),
	mStationOrbit(nullptr),
	mStation(nullptr)
{
	AddChild(make_unique<Light>());
	
	InitializeOpenxr(monoWindow);
	InitializeOgre();
	
	//if (remoteSkeletonAuthority)
	//	mSkeletonController = CreateSkeletonController(*remoteSkeletonAuthority);

	if (mSkeletonController)
	{
		//constexpr auto zeroLength = Pose::Length::from_value(0);

		const auto &skeleton = mSkeletonController->GetSkeleton();
		const auto viewerSpace = GetSpace();

		mSkeletonController->SetOrigin
		(
			viewerSpace/*.OffsetBy
			(
				Pose
				(
					0*cm, -10*cm, -10*cm//, // HACK: Visually line up hand with real life hands in Zed+Leap setup.
					rotx_quat(-quarter_tau) * roty_quat(half_tau)
				)
			)*/
		);
		//mSkeletonController->SetOrigin(viewerSpace.OffsetBy(Pose(zeroLength, zeroLength, zeroLength, rotx_quat(-quarter_tau) * roty_quat(half_tau))));
		//mSkeletonController->SetOrigin(viewerSpace.OffsetBy(Pose(0.0*m, 0.0*m, -0.5*Human::ThumbTipReach::cRoughAvg, rotx_quat(-quarter_tau) * roty_quat(half_tau))));
		AddChild(make_unique<SkeletonOverlay>(&skeleton));
		mHandGestures = make_unique<HandGestureController>(this, &skeleton);

		mHandLeftPalmMovedConnection =
			skeleton.LeftArm.Hand.Palm.Center.GetSpace().AddRelationChangedHandler
			(
				viewerSpace, bind(&OpenxrViewer::HandleHandsMoved, this)
			);

		mHandRightPalmMovedConnection =
			skeleton.RightArm.Hand.Palm.Center.GetSpace().AddRelationChangedHandler
			(
				viewerSpace, bind(&OpenxrViewer::HandleHandsMoved, this)
			);
	}

	mStation = make_unique<Station>(this);
}

OpenxrViewer::~OpenxrViewer()
{
	mImpl->Session.End();
}

namespace
{
	XrGraphicsBindingOpenGLXlibKHR GetOpenglXlibGraphicsBinding(Ogre::RenderWindow *ogreWindow)
	{
		GLXDrawable glxWindow;
		Display *xDisplay;//Display *xXDisplay;
		Ogre::GLContext *ogreGlContext;

		ogreWindow->getCustomAttribute("WINDOW", &glxWindow);
		ogreWindow->getCustomAttribute("DISPLAY", &xDisplay);
		//ogreWindow->getCustomAttribute("XDISPLAY", &xXDisplay);
		ogreWindow->getCustomAttribute("GLCONTEXT", &ogreGlContext);

		GLXContext glxContext = static_cast<Ogre::GLXContext*>(ogreGlContext)->mContext;

		XWindowAttributes xWindowAttrs;
		XGetWindowAttributes(xDisplay, glxWindow, &xWindowAttrs);

		uint32_t xVisualId = XVisualIDFromVisual(xWindowAttrs.visual);
		uint32_t glxFbConfigId;
		glXQueryDrawable(xDisplay, glxWindow, GLX_FBCONFIG_ID, &glxFbConfigId);

		const int glxAttrs[] = { GLX_FBCONFIG_ID, int(glxFbConfigId), None };
		int glxChosenFbConfigCount;

		GLXFBConfig *glxFbConfigs = glXChooseFBConfig(xDisplay, XScreenNumberOfScreen(xWindowAttrs.screen), glxAttrs, &glxChosenFbConfigCount);

		if (glxChosenFbConfigCount != 1)
			throw logic_error("Internal Kros Error: Either GLX is not cooperating, or Kros screwed up.");

		GLXFBConfig glxFbConfig = glxFbConfigs[0];

		return
			XrGraphicsBindingOpenGLXlibKHR
			{
				XR_TYPE_GRAPHICS_BINDING_OPENGL_XLIB_KHR,
				nullptr,
				xDisplay,
				xVisualId,
				glxFbConfig,
				glxWindow,
				glxContext
			};
	}

	/*
	XrGraphicsBindingEGLMNDX GetEglGraphicsBinding(Ogre::RenderWindow *window)
	{
		EGLDisplay display;
		EGLConfig config;
		EGLint configCount;

		ogreWindow->getCustomAttribute("DISPLAY", &display);

		const EGLint configAttributes[] = { EGL_CONFIG_ID, configId, EGL_NONE };
		eglChooseConfig
		(
			display,
			configAttributes
			&config,
			1,
			&configCount
		);

		if (configCount != 1)
			throw logic_error("Internal Kros Error: Either EGL is not cooperating, or Kros screwed up.");

		return
			XrGraphicsBindingEGLMNDX
			{
				XR_TYPE_GRAPHICS_BINDING_EGL_MNDX,
				nullptr,
				&eglGetProcAddress,
				display,
				config,
				eglGetCurrentContext()
			};
	}
	*/
}

void OpenxrViewer::InitializeOpenxr(Ogre::RenderWindow *monoWindow)
{
	auto layers = Xr::GetApiLayers();
	
	for (const auto &layer : layers)
		cout << "API Layer: \"" << layer.GetName() << "\"" << endl;
	
	Xr::InstanceCreateInfo instanceCreateInfo;
	instanceCreateInfo.SetApplicationName("Kros SDK Simulator");
	instanceCreateInfo.SetApplicationVersion(1);
	instanceCreateInfo.SetApiVersion(Xr::Version::OpenxrCurrentApiVersion);
	
	instanceCreateInfo.AddEnabledExtension("XR_EXT_debug_utils");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_convert_timespec_time");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_opengl_enable");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_vulkan_enable");
	//instanceCreateInfo.AddEnabledExtension("XR_MND_headless");
	
	mImpl->Instance = Xr::Instance(instanceCreateInfo);
	auto system = mImpl->Instance.GetSystem(XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY);
	
	const auto graphicsBinding = GetOpenglXlibGraphicsBinding(monoWindow);
	
	// TODO: Add Graphics Requirement stuff to wrapper API.
	
	const auto getGraphicsRequirements =
		mImpl->Instance.GetProcedure<PFN_xrGetOpenGLGraphicsRequirementsKHR>("xrGetOpenGLGraphicsRequirementsKHR");
	
	XrGraphicsRequirementsOpenGLKHR graphicsRequirements = {};
	graphicsRequirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_KHR;
	graphicsRequirements.next = nullptr;
	{
		Xr::Result r = getGraphicsRequirements(mImpl->Instance, system.GetId(), &graphicsRequirements);
		
		if (!r.GetIsSuccess())
			throw system_error(make_error_code(r));
	}
	GLint currentOpenglMajor;
	GLint currentOpenglMinor;
	glGetIntegerv(GL_MAJOR_VERSION, &currentOpenglMajor);
	glGetIntegerv(GL_MINOR_VERSION, &currentOpenglMinor);
	Xr::Version currentOpengl = Xr::Version(currentOpenglMajor, currentOpenglMinor);

	if (currentOpengl < Xr::Version(graphicsRequirements.minApiVersionSupported))
		throw runtime_error("OpenXR runtime requires a newer version of OpenGL.");
	
	Xr::SessionCreateInfo sessionCreateInfo(system.GetId());
	// TODO: SessionCreateInfo Extension mechanism
	sessionCreateInfo.SetNext(&graphicsBinding);
	mImpl->Session = mImpl->Instance.CreateSession(sessionCreateInfo);
	
	for (const auto spaceFrame : mImpl->Session.GetReferenceSpaceFrames())
	{
		switch (spaceFrame)
		{
			case Xr::ReferenceSpaceFrame::View:
				mImpl->ViewSpace = mImpl->Session.GetSpace(Xr::ReferenceSpaceFrame::View);
				break;
			case Xr::ReferenceSpaceFrame::Stage:
				mImpl->StageSpace = mImpl->Session.GetSpace(Xr::ReferenceSpaceFrame::Stage);
				break;
		}
	}
	
	// TODO: Create Action Spaces, Attach Action Sets
	
	const auto swapchainFormats = mImpl->Session.GetSwapchainFormats();
	optional<int64_t> swapchainFormat;
	
	for (const auto format : swapchainFormats)
	{
		switch (format)
		{
			case int64_t(Xr::OpenglImageFormat::Rgb8):
				break;
			case int64_t(Xr::OpenglImageFormat::Rgb32f):
				break;
			case int64_t(Xr::OpenglImageFormat::Rgba8):
				swapchainFormat = int64_t(Xr::OpenglImageFormat::Rgba8);
				break;
			case int64_t(Xr::OpenglImageFormat::Rgba32f):
				break;
		}
	}
	
	mImpl->ViewConfigurationType = Xr::ViewConfigurationType::PrimaryStereo;
	auto viewConfig = system.GetViewConfiguration(mImpl->ViewConfigurationType);

	vector<Video::StereoChannel> viewChannels;

	switch (viewConfig.GetType())
	{
		case Xr::ViewConfigurationType::PrimaryMono:
			viewChannels.emplace_back(Video::StereoChannel::Center);
			break;
		case Xr::ViewConfigurationType::PrimaryStereo:
			viewChannels.emplace_back(Video::StereoChannel::Left);
			viewChannels.emplace_back(Video::StereoChannel::Right);
			break;
		// TODO: PrimaryQuadVarjo
	}

	auto sceneNode = GetSceneNode();
	auto cameraNode = sceneNode->createChildSceneNode();
	cameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);

	const auto views = viewConfig.GetViews();
	mImpl->Views.reserve(views.size());
	for (size_t i = 0; i < views.size(); ++i)
	{
		const auto &view = views[i];
		optional<Video::StereoChannel> stereoChannel = nullopt;

		if (i < viewChannels.size())
			stereoChannel = viewChannels[i];

		Xr::SwapchainCreateInfo swapchainCreateInfo(swapchainFormat.value(), view);
		
		auto swapchain = mImpl->Session.CreateSwapchain(swapchainCreateInfo);
		
		auto viewSpaceOrigin = make_shared<SpaceOrigin>();
		auto viewerView = AddView(stereoChannel, viewSpaceOrigin);
		viewerView->SetRecommendedImageResolution(view.GetRecommendedImageSize());
		// TODO: SetMaxImageResolution
		// TODO: SwapchainSampleCount?

		auto &implView =
			mImpl->Views.emplace_back(move(viewerView), move(viewSpaceOrigin), move(swapchain), swapchainCreateInfo, cameraNode, monoWindow);

		implView.Images = implView.Swapchain.GetImages<Xr::OpenglImage>();

		if (mCompositor)
			mCompositor->SetViewRenderTarget(implView.GetViewerView(), implView.RenderTarget, true);
	}
	
	mViewDebug = AddView(nullopt, mImpl->Views.at(1).GetViewerView()->GetSpace());
	mCompositor->SetViewRenderTarget(mViewDebug.get(), monoWindow);
	
	OgreBites::WindowEventUtilities::addWindowEventListener(monoWindow, this);
	windowResized(monoWindow);
	
	optional<Xr::EnvironmentBlendMode> environmentBlendMode;
	for (const auto ebm : viewConfig.GetEnvironmentBlendModes())
	{
		switch (ebm)
		{
			//case Xr::EnvironmentBlendMode::AlphaBlend:
			//	environmentBlendMode = ebm;
			//	break;
			case Xr::EnvironmentBlendMode::Opaque:
				if (environmentBlendMode != Xr::EnvironmentBlendMode::AlphaBlend)
					environmentBlendMode = ebm;
				break;
			case Xr::EnvironmentBlendMode::Additive:
				break;
		}
	}
	mImpl->EnvironmentBlendMode = environmentBlendMode.value();
}

void OpenxrViewer::InitializeOgre()
{
}

void OpenxrViewer::Update()
{
	auto &instance = mImpl->Instance;
	
	while (auto event = instance.PollEvent())
	{
		switch (event->GetType())
		{
			case XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED:
			{
				const Xr::SessionStateChangedEvent eventSsc(move(*event));
				
				mImpl->SessionState = eventSsc.GetState();
			}
				break;
			case XR_TYPE_EVENT_DATA_EVENTS_LOST:
			{
				const Xr::EventsLostEvent eventEl(move(*event));
				
				// TODO:
			}
				break;
			case XR_TYPE_EVENT_DATA_BUFFER:
				cout << "Event Type: XR_TYPE_EVENT_DATA_BUFFER ? why?" << endl;
				break;
			default:
			{
				char eventTypeString[XR_MAX_STRUCTURE_NAME_SIZE];
				xrStructureTypeToString(instance, event->GetType(), eventTypeString);
				
				cout << "Event Type: " << string(eventTypeString) << endl;
			}
				break;
		}
	}
	
	if (mImpl->SessionState == Xr::SessionState::Ready)
	{
		Xr::Result r;

		mImpl->Session.Begin(mImpl->ViewConfigurationType, r);

		if (r.GetIsSuccess())
			mImpl->SessionState = Xr::SessionState::Synchronized;
		else if (r != XR_ERROR_SESSION_RUNNING)
			throw system_error(make_error_code(r));
	}
	else if (mImpl->SessionState == Xr::SessionState::Stopping)
		mImpl->Session.End();
	
	if (!mImpl->SessionState.GetIsRunning())
		return;
	
	if (mImpl->SessionState.GetIsFocused())
	{
		// TODO: Use Action Subsets
		//mImpl->Session.SyncActions({});
		
		// TODO: Get Action States, Locate Space, Haptic Feedback, Request Exit Session
	}
	
	if (mImpl->SessionState.GetIsSynchronized())
	{
		Xr::FrameState frameState = mImpl->Session.WaitFrame();
		mImpl->Session.BeginFrame();
		
		const auto predictedDisplayTime = frameState.GetPredictedDisplayTime();
		
		if (mImpl->SessionState.GetIsVisible() and frameState.GetShouldRender())
		{
			auto &views = mImpl->Views;
			vector<uint32_t> imageIndexes;
			
			for (auto &view : views)
				imageIndexes.push_back(view.Swapchain.AcquireImageIndex());
			
			for (auto &view : views)
			{
				while (!view.Swapchain.WaitImage(frameState.GetPredictedDisplayPeriod()))
					;
			}
			
			const auto viewsLocated =
				mImpl->Session.LocateViews
				(
					mImpl->ViewConfigurationType,
					predictedDisplayTime,
					mImpl->ViewSpace
				);
			
			if (const auto &stageSpace = mImpl->StageSpace)
			{
				// TODO: Locate relative to Viewer, not Stage.
				const auto viewerPose = mImpl->ViewSpace.Locate(*stageSpace, predictedDisplayTime).GetPose();
				
				if (viewerPose)
					SetPose(*viewerPose);
			}

			UpdateRlTracking();

			if (mArCameraSet)
				mArCameraSet->Update();
			
			if (mSkeletonController)
				mSkeletonController->Update();
			
			for (size_t v = 0; v < views.size(); ++v)
				views[v].Update(GetSpace(), viewsLocated[v]);

			if (mCompositor)
				mCompositor->Render(Render());

			for (size_t v = 0; v < views.size(); ++v)
			{
				auto &view = views[v];

				view.RenderTarget->update(true);

				const auto &texture = view.Texture;

				for (decltype(texture->getNumMipmaps()) i = 0; i < texture->getNumMipmaps(); ++i)
				{
					glCopyImageSubData
					(
						texture->getGLID(), texture->getGL3PlusTextureTarget(), i,
						0, 0, 0,
						view.Images[imageIndexes[v]].GetTexture(), texture->getGL3PlusTextureTarget(), i,
						0, 0, 0,
						texture->getWidth(), texture->getHeight(), texture->getDepth()
					);
				}
			}

			mWindow->update(true);

			for (auto &view : views)
				view.Swapchain.ReleaseImage();
			
			{
				const auto layerVrFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT; // TODO: Other flags?
				auto layerVr = make_unique<Xr::ProjectionCompositionLayer>(layerVrFlags, mImpl->ViewSpace);
				
				for (size_t v = 0; v < viewsLocated.size(); ++v)
				{
					const auto subimage = Xr::SwapchainSubimage(views[v].Swapchain, views[v].ImageSize);
					
					layerVr->AddView(viewsLocated[v], subimage);
				}
				
				vector<unique_ptr<Xr::CompositionLayer>> layers;
				layers.push_back(move(layerVr));
				
				mImpl->Session.EndFrame(predictedDisplayTime, mImpl->EnvironmentBlendMode, std::move(layers));
			}
		}
		else
			mImpl->Session.EndFrame(predictedDisplayTime, mImpl->EnvironmentBlendMode, vector<unique_ptr<Xr::CompositionLayer>>());
	}
	
	if (mHandGestures)
		mHandGestures->InjectInto(GetRoot());
}

OpenxrViewer::Frequency OpenxrViewer::GetAverageFramerate()
{
	// Lock Ogre
	const auto sceneNode = GetSceneNode();

	if (mImpl->Views.size() > 0)
		return mImpl->Views.at(0).RenderTarget->getStatistics().avgFPS / si::seconds;
	else
		return 0.0 / si::seconds;
}

OpenxrViewer::Frequency OpenxrViewer::GetArPossibleFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetPossibleFramerate();
	else
		return Frequency::from_value(0);
}

OpenxrViewer::Frequency OpenxrViewer::GetArActualFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetActualFramerate();
	else
		return Frequency::from_value(0);
}

OpenxrViewer::Duration OpenxrViewer::GetArLatency()
{
	if (mArCameraSet)
		return mArCameraSet->GetLatency();
	else
		return Duration::from_value(numeric_limits<double>::infinity());
}

const Skeleton *OpenxrViewer::GetSkeleton() const
{
	if (mSkeletonController)
		return &mSkeletonController->GetSkeleton();
	else
		return nullptr;
}

Station *OpenxrViewer::GetStation()
{
	return mStation.get();
}

Orbit *OpenxrViewer::GetStationOrbit()
{
	return mStationOrbit.get();
}

void OpenxrViewer::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	if (newParent)
	{
		auto viewerSpace = GetSpace();
		auto worldSpace = newParent->GetSpace();

		mStationOrbitAnchor = make_unique<SpatialAnchor>(viewerSpace, worldSpace);
		mStationOrbit = make_unique<Orbit>(worldSpace, viewerSpace);

		mStationOrbitAnchor->SetInnerEntity(mStationOrbit.get());
		mStationOrbit->SetMountedEntity(mStation.get());
		AddChild(mStationOrbitAnchor.get());
	}
	else
	{
		mStationOrbitAnchor = nullptr;
		mStationOrbit = nullptr;
	}
}

void OpenxrViewer::HandleHandsMoved()
{
	if (mSkeletonController)
	{
		constexpr Length escapeGestureDistance = 12*cm;

		const auto viewerSpace = GetSpace();

		const auto &skeleton = mSkeletonController->GetSkeleton();
		const auto leftPalmPos = skeleton.LeftArm.Hand.Palm.Center.GetSpace().GetRelationPosition(viewerSpace);
		const auto rightPalmPos = skeleton.RightArm.Hand.Palm.Center.GetSpace().GetRelationPosition(viewerSpace);

		if
		(
			(leftPalmPos and (mag(*leftPalmPos) < escapeGestureDistance)) or
			(rightPalmPos and (mag(*rightPalmPos) < escapeGestureDistance))
		)
			SetIsVrActivityWindowStubPresented(true);
		else
			SetIsVrActivityWindowStubPresented(false);
	}
}

void OpenxrViewer::windowResized(Ogre::RenderWindow* rw)
{
	unsigned int width, height, depth;
	int left, top;
	rw->getMetrics(width, height, depth, left, top);

	const double aspectRatio = double(width)/double(height);
	const quantity<si::plane_angle> fovY(50 * degree::degrees);

	mViewDebug->SetFov(Utils::Geometry::Fov(2 * atan(tan(fovY/2) * aspectRatio), fovY));
	mViewDebug->SetRecommendedImageResolution(width, height);
}
