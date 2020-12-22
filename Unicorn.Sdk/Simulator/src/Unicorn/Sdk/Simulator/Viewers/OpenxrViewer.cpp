#include "OpenxrViewer.hpp"

#include <boost/qvm/vec_operations.hpp>

#include <openxr/openxr.h>
#include <OgreRenderWindow.h>

#include <Unicorn/Utils/Math/Constants.hpp>

#include <Unicorn/Xr/Light.hpp>
#include <Unicorn/Xr/Input/SkeletonOverlays/SkeletonOverlay.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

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

#include "Unicorn/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"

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

namespace Oxr = ::Xr;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Aux::Media;

using Unicorn::Xr::Light;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;
using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::detail;

namespace
{
	class ViewDetails
	{
		public:
			Oxr::Swapchain Swapchain;
			vec<uint32_t, 2> ImageSize;
			shared_ptr<Ogre::GL3PlusTexture> Texture;
			Ogre::RenderTarget *RenderTarget;
			vector<Oxr::OpenglImage> Images;
			
			ViewDetails
			(
				unique_ptr<View> viewerView,
				shared_ptr<SpaceOrigin> spaceOrigin,
				Oxr::Swapchain swapchain,
				const Oxr::SwapchainCreateInfo &swapchainInfo, Ogre::SceneNode *cameraNode,
				Ogre::RenderWindow *ogreWindow
			);

			const View *GetViewerView() const;
			optional<Video::StereoChannel> GetStereoChannel() const;

			void Update(Space viewerSpace, const Oxr::View &view);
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
		Oxr::Swapchain swapchainMoved, const Oxr::SwapchainCreateInfo &swapchainInfo, Ogre::SceneNode *cameraNode,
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
			const auto formatOxr = Oxr::OpenglImageFormat(swapchainInfo.GetFormat());
			Ogre::PixelFormat formatOgre;
			
			switch (formatOxr)
			{
				case Oxr::OpenglImageFormat::Rgba8:
					formatOgre = Ogre::PixelFormat::PF_R8G8B8A8;
					break;
				default:
					throw logic_error("Internal Unicorn Error: Unicorn does not support pixel format used by OpenXR.");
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

	inline void ViewDetails::Update(Space viewerSpace, const Oxr::View &view)
	{
		mSpaceOrigin->Update(viewerSpace, SpaceRelation::GetStaticRelation(view.GetPosition(), view.GetOrientation()));
		mViewerView->SetFov(view.GetFov());
	}
}

struct OpenxrViewer::Impl
{
	Oxr::Instance Instance;
	Oxr::ViewConfigurationType ViewConfigurationType;
	Oxr::Session Session;
	Oxr::SessionState SessionState;
	Oxr::Space ViewSpace;
	std::optional<Oxr::Space> StageSpace;
	vector<ViewDetails> Views;
	Oxr::EnvironmentBlendMode EnvironmentBlendMode;
	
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
	const optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority
) :
	SimulatorViewer("OpenXR Simulator Viewer", earth, move(rlCameraSet)),
	//mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mImpl(make_unique<Impl>()),
	mCompositor(make_unique<Compositor>(true)),
	mStationOrbitAnchor(nullptr),
	mStationOrbit(nullptr),
	mStation(nullptr)
{
	AddChild(make_unique<Light>());
	
	InitializeOpenxr(monoWindow);
	InitializeOgre();
	
	if (remoteSkeletonAuthority)
		mSkeletonController = CreateSkeletonController(*remoteSkeletonAuthority);

	if (mSkeletonController)
	{
		//constexpr auto zeroLength = Pose::Length::from_value(0);

		const auto &skeleton = mSkeletonController->GetSkeleton();
		const auto viewerSpace = GetSpace();

		mSkeletonController->SetOrigin
		(
			viewerSpace.OffsetBy
			(
				Pose
				(
					0*cm, -12*cm, 0*cm, // HACK: Visually line up hand with real life hands in Zed+Leap setup.
					rotx_quat(-quarter_tau) * roty_quat(half_tau)
				)
			)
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
			throw logic_error("Internal Unicorn Error: Either GLX is not cooperating, or Unicorn screwed up.");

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
			throw logic_error("Internal Unicorn Error: Either EGL is not cooperating, or Unicorn screwed up.");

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
	auto layers = Oxr::GetApiLayers();
	
	for (const auto &layer : layers)
		cout << "API Layer: \"" << layer.GetName() << "\"" << endl;
	
	Oxr::InstanceCreateInfo instanceCreateInfo;
	instanceCreateInfo.SetApplicationName("Unicorn SDK Simulator");
	instanceCreateInfo.SetApplicationVersion(1);
	instanceCreateInfo.SetApiVersion(Oxr::Version::OpenxrCurrentApiVersion);
	
	instanceCreateInfo.AddEnabledExtension("XR_EXT_debug_utils");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_convert_timespec_time");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_opengl_enable");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_vulkan_enable");
	//instanceCreateInfo.AddEnabledExtension("XR_MND_headless");
	
	mImpl->Instance = Oxr::Instance(instanceCreateInfo);
	auto system = mImpl->Instance.GetSystem(XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY);
	
	const auto graphicsBinding = GetOpenglXlibGraphicsBinding(monoWindow);
	
	// TODO: Add Graphics Requirement stuff to wrapper API.
	
	const auto getGraphicsRequirements =
		mImpl->Instance.GetProcedure<PFN_xrGetOpenGLGraphicsRequirementsKHR>("xrGetOpenGLGraphicsRequirementsKHR");
	
	XrGraphicsRequirementsOpenGLKHR graphicsRequirements = {};
	graphicsRequirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_KHR;
	graphicsRequirements.next = nullptr;
	{
		Oxr::Result r = getGraphicsRequirements(mImpl->Instance, system.GetId(), &graphicsRequirements);
		
		if (!r.GetIsSuccess())
			throw system_error(make_error_code(r));
	}
	GLint currentOpenglMajor;
	GLint currentOpenglMinor;
	glGetIntegerv(GL_MAJOR_VERSION, &currentOpenglMajor);
	glGetIntegerv(GL_MINOR_VERSION, &currentOpenglMinor);
	Oxr::Version currentOpengl = Oxr::Version(currentOpenglMajor, currentOpenglMinor);

	if (currentOpengl < Oxr::Version(graphicsRequirements.minApiVersionSupported))
		throw runtime_error("OpenXR runtime requires a newer version of OpenGL.");
	
	Oxr::SessionCreateInfo sessionCreateInfo(system.GetId());
	// TODO: SessionCreateInfo Extension mechanism
	sessionCreateInfo.SetNext(&graphicsBinding);
	mImpl->Session = mImpl->Instance.CreateSession(sessionCreateInfo);
	
	for (const auto spaceFrame : mImpl->Session.GetReferenceSpaceFrames())
	{
		switch (spaceFrame)
		{
			case Oxr::ReferenceSpaceFrame::View:
				mImpl->ViewSpace = mImpl->Session.GetSpace(Oxr::ReferenceSpaceFrame::View);
				break;
			case Oxr::ReferenceSpaceFrame::Stage:
				mImpl->StageSpace = mImpl->Session.GetSpace(Oxr::ReferenceSpaceFrame::Stage);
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
			case int64_t(Oxr::OpenglImageFormat::Rgb8):
				break;
			case int64_t(Oxr::OpenglImageFormat::Rgb32f):
				break;
			case int64_t(Oxr::OpenglImageFormat::Rgba8):
				swapchainFormat = int64_t(Oxr::OpenglImageFormat::Rgba8);
				break;
			case int64_t(Oxr::OpenglImageFormat::Rgba32f):
				break;
		}
	}
	
	mImpl->ViewConfigurationType = Oxr::ViewConfigurationType::PrimaryStereo;
	auto viewConfig = system.GetViewConfiguration(mImpl->ViewConfigurationType);

	vector<Video::StereoChannel> viewChannels;

	switch (viewConfig.GetType())
	{
		case Oxr::ViewConfigurationType::PrimaryMono:
			viewChannels.emplace_back(Video::StereoChannel::Center);
			break;
		case Oxr::ViewConfigurationType::PrimaryStereo:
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

		Oxr::SwapchainCreateInfo swapchainCreateInfo(swapchainFormat.value(), view);
		
		auto swapchain = mImpl->Session.CreateSwapchain(swapchainCreateInfo);
		
		auto viewSpaceOrigin = make_shared<SpaceOrigin>();
		auto viewerView = AddView(stereoChannel, viewSpaceOrigin);
		viewerView->SetRecommendedImageResolution(view.GetRecommendedImageSize());
		// TODO: SetMaxImageResolution
		// TODO: SwapchainSampleCount?

		auto &implView =
			mImpl->Views.emplace_back(move(viewerView), move(viewSpaceOrigin), move(swapchain), swapchainCreateInfo, cameraNode, monoWindow);

		implView.Images = implView.Swapchain.GetImages<Oxr::OpenglImage>();

		if (mCompositor)
			mCompositor->SetViewRenderTarget(implView.GetViewerView(), implView.RenderTarget);
	}
	
	optional<Oxr::EnvironmentBlendMode> environmentBlendMode;
	for (const auto ebm : viewConfig.GetEnvironmentBlendModes())
	{
		switch (ebm)
		{
			//case Oxr::EnvironmentBlendMode::AlphaBlend:
			//	environmentBlendMode = ebm;
			//	break;
			case Oxr::EnvironmentBlendMode::Opaque:
				if (environmentBlendMode != Oxr::EnvironmentBlendMode::AlphaBlend)
					environmentBlendMode = ebm;
				break;
			case Oxr::EnvironmentBlendMode::Additive:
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
				const Oxr::SessionStateChangedEvent eventSsc(move(*event));
				
				mImpl->SessionState = eventSsc.GetState();
			}
				break;
			case XR_TYPE_EVENT_DATA_EVENTS_LOST:
			{
				const Oxr::EventsLostEvent eventEl(move(*event));
				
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
	
	if (mImpl->SessionState == Oxr::SessionState::Ready)
	{
		Oxr::Result r;

		mImpl->Session.Begin(mImpl->ViewConfigurationType, r);

		if (r.GetIsSuccess())
			mImpl->SessionState = Oxr::SessionState::Synchronized;
		else if (r != XR_ERROR_SESSION_RUNNING)
			throw system_error(make_error_code(r));
	}
	else if (mImpl->SessionState == Oxr::SessionState::Stopping)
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
		Oxr::FrameState frameState = mImpl->Session.WaitFrame();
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
			
			for (auto &view : views)
				view.Swapchain.ReleaseImage();
			
			{
				const auto layerVrFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT; // TODO: Other flags?
				auto layerVr = make_unique<Oxr::ProjectionCompositionLayer>(layerVrFlags, mImpl->ViewSpace);
				
				for (size_t v = 0; v < viewsLocated.size(); ++v)
				{
					const auto subimage = Oxr::SwapchainSubimage(views[v].Swapchain, views[v].ImageSize);
					
					layerVr->AddView(viewsLocated[v], subimage);
				}
				
				vector<unique_ptr<Oxr::CompositionLayer>> layers;
				layers.push_back(move(layerVr));
				
				mImpl->Session.EndFrame(predictedDisplayTime, mImpl->EnvironmentBlendMode, std::move(layers));
			}
		}
		else
			mImpl->Session.EndFrame(predictedDisplayTime, mImpl->EnvironmentBlendMode, vector<unique_ptr<Oxr::CompositionLayer>>());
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
