#include "OpenxrViewer.hpp"

#include <openxr/openxr.h>
#include <OgreRenderWindow.h>

#include <Unicorn/Xr/Light.hpp>

#include <GL/glcorearb.h>
#include <GL/glx.h>
#include <X11/Xlib.h>
#define XR_USE_GRAPHICS_API_OPENGL
#define XR_USE_PLATFORM_XLIB
#include <openxr/openxr_platform.h>

#include <OgreTextureManager.h>
#include <OgreGLTextureCommon.h>
#include <OgreGL3PlusTexture.h>

#include "detail/Xr/Instance.hpp"
#include "detail/Xr/OpenglImage.hpp"
#include "detail/Xr/Events/SessionStateChangedEvent.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

namespace Oxr = ::Xr;

using Unicorn::Xr::Light;
using namespace Unicorn::Xr::Geolocation;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;

namespace
{
	struct View
	{
		Oxr::Swapchain Swapchain;
		shared_ptr<Ogre::GL3PlusTexture> RenderTarget;
		vector<Oxr::OpenglImage> Images;
		
		inline View(Oxr::Swapchain swapchain, shared_ptr<Ogre::GL3PlusTexture> renderTarget) :
			Swapchain(move(swapchain)),
			RenderTarget(move(renderTarget))
		{
		}
	};
}

struct OpenxrViewer::Impl
{
	Oxr::Instance Instance;
	Oxr::ViewConfigurationType ViewConfigurationType;
	Oxr::Session Session;
	Oxr::SessionState SessionState;
	Oxr::Space ViewSpace;
	vector<View> Views;
	Oxr::EnvironmentBlendMode EnvironmentBlendMode;
	
	inline Impl() :
		SessionState(XR_SESSION_STATE_UNKNOWN)
	{
	}
};

OpenxrViewer::OpenxrViewer
(
	Ogre::RenderWindow *monoWindow,
	Earth *earth
) :
	SimulatorViewer("OpenXR Simulator Viewer", earth),
	mImpl(make_unique<Impl>())
{
	AddChild(make_unique<Light>());
	
	InitializeOpenxr(monoWindow);
	InitializeOgre();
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
		Display *xDisplay;
		GLXContext glxContext;
		
		ogreWindow->getCustomAttribute("WINDOW", &glxWindow);
		//ogreWindow->getCustomAttribute("DISPLAY" <or> "XDISPLAY", &xDisplay);
		ogreWindow->getCustomAttribute("XDISPLAY", &xDisplay);
		ogreWindow->getCustomAttribute("GLXCONTEXT", &glxContext);
		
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
	
	shared_ptr<Ogre::GL3PlusTexture> InitializeRenderTarget(const Oxr::Swapchain &swapchain, const Oxr::SwapchainCreateInfo &swapchainInfo)
	{
		const auto width = swapchainInfo.GetWidth();
		const auto height = swapchainInfo.GetHeight();
		
		if (swapchainInfo.GetSampleCount() != 1)
			throw logic_error("Internal Unicorn Error: Confusion over sample count vs texture depth?");
		const auto depth = swapchainInfo.GetSampleCount();
		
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
					"OpenxrView" + to_string(uint64_t((XrSwapchain)(swapchain))),
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
					Ogre::TEX_TYPE_2D,
					width, height, depth, numMipmaps,
					formatOgre,
					Ogre::TU_RENDERTARGET
				);

		if (auto ogreGlTexture = dynamic_pointer_cast<Ogre::GL3PlusTexture>(ogreTexture))
			return ogreGlTexture;
		else
			throw logic_error("Ogre not using OpenGL 3+!");

		// TODO: else if GL compatibility.
	}
}

void OpenxrViewer::InitializeOpenxr(Ogre::RenderWindow *monoWindow)
{
	Oxr::InstanceCreateInfo instanceCreateInfo;
	instanceCreateInfo.SetApplicationName("Unicorn SDK Simulator");
	instanceCreateInfo.SetApplicationVersion(1);
	instanceCreateInfo.SetApiVersion(Oxr::Version(1, 0, 0));
	
	instanceCreateInfo.AddEnabledExtension("XR_EXT_debug_utils");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_convert_timespec_time");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_opengl_enable");
	instanceCreateInfo.AddEnabledExtension("XR_KHR_vulkan_enable");
	instanceCreateInfo.AddEnabledExtension("XR_MND_headless");
	
	mImpl->Instance = Oxr::Instance(instanceCreateInfo);
	auto system = mImpl->Instance.GetSystem(XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY);
	
	const auto graphicsBinding = GetOpenglXlibGraphicsBinding(monoWindow);
	
	Oxr::SessionCreateInfo sessionCreateInfo(system.GetId());
	// TODO: SessionCreateInfo Extension mechanism
	sessionCreateInfo.SetNext(&graphicsBinding);
	mImpl->Session = mImpl->Instance.CreateSession(sessionCreateInfo);
	
	// TODO: Enumerate Reference Spaces
	
	mImpl->ViewSpace = mImpl->Session.GetSpace(Oxr::ReferenceSpaceFrame::View);
	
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
	
	const auto views = viewConfig.GetViews();
	mImpl->Views.reserve(views.size());
	for (const auto view : views)
	{
		Oxr::SwapchainCreateInfo swapchainCreateInfo(swapchainFormat.value(), view);
		
		auto swapchain = mImpl->Session.CreateSwapchain(swapchainCreateInfo);
		auto renderTarget = InitializeRenderTarget(swapchain, swapchainCreateInfo);
		
		auto &implView = mImpl->Views.emplace_back(move(swapchain), move(renderTarget));
		
		implView.Images = implView.Swapchain.GetImages<Oxr::OpenglImage>();
	}
	
	optional<Oxr::EnvironmentBlendMode> environmentBlendMode;
	for (const auto ebm : viewConfig.GetEnvironmentBlendModes())
	{
		switch (ebm)
		{
			case Oxr::EnvironmentBlendMode::AlphaBlend:
				environmentBlendMode = ebm;
				break;
			case Oxr::EnvironmentBlendMode::Opaque:
				if (environmentBlendMode != Oxr::EnvironmentBlendMode::AlphaBlend)
					environmentBlendMode = ebm;
				break;
			case Oxr::EnvironmentBlendMode::Additive:
				break;
		}
	}
	mImpl->EnvironmentBlendMode = environmentBlendMode.value();
	
	mImpl->Session.Begin(viewConfig.GetType());
	
	cout << "Tests Okay." << endl;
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
			default:
			{
				char eventTypeString[XR_MAX_STRUCTURE_NAME_SIZE];
				xrStructureTypeToString(instance, event->GetType(), eventTypeString);
				
				cout << "Event Type: " << string(eventTypeString) << endl;
			}
		}
	}
	
	if (mImpl->SessionState.GetIsFocused())
	{
		// TODO: Use Action Subsets
		mImpl->Session.SyncActions({});
		
		// TODO: Get Action States, Locate Space, Haptic Feedback, Request Exit Session
	}
	
	if (mImpl->SessionState.GetIsSynchronized())
	{
		Oxr::FrameState frameState = mImpl->Session.WaitFrame();
		mImpl->Session.BeginFrame();
		
		const auto predictedDisplayTime = frameState.GetPredictedDisplayTime();
		
		if (mImpl->SessionState.GetIsVisible() and frameState.GetShouldRender())
		{
			vector<uint32_t> imageIndexes;
			
			for (auto &view : mImpl->Views)
				imageIndexes.push_back(view.Swapchain.AcquireImageIndex());
			
			for (auto &view : mImpl->Views)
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
			
			// TODO: Locate Space
			// TODO: Graphics Work
			
			for (auto &view : mImpl->Views)
				view.Swapchain.ReleaseImage();
		}
		
		mImpl->Session.EndFrame(predictedDisplayTime, mImpl->EnvironmentBlendMode);
	}
}

double OpenxrViewer::GetAverageFps()
{
	// TODO

	return 0;
}

double OpenxrViewer::GetArPossibleFps()
{
	// TODO:
	
	return 0;
}

double OpenxrViewer::GetArActualFps()
{
	// TODO:
	
	return 0;
}

OpenxrViewer::Duration OpenxrViewer::GetArLatency()
{
	// TODO: 
	
	return Duration::from_value(numeric_limits<double>::infinity());
}
