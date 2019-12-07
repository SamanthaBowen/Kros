#include "OpenxrViewer.hpp"

#include <openxr/openxr.h>
#include <OgreRenderWindow.h>

#include <Unicorn/Xr/Light.hpp>

#define XR_USE_GRAPHICS_API_OPENGL
#define XR_USE_PLATFORM_XLIB
#include <GL/glx.h>
#include <X11/Xlib.h>
#include <openxr/openxr_platform.h>

#include "detail/Xr/Instance.hpp"
#include "detail/Xr/Events/SessionStateChangedEvent.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

namespace Oxr = ::Xr;

using Unicorn::Xr::Light;
using namespace Unicorn::Xr::Geolocation;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;

struct OpenxrViewer::Impl
{
	Oxr::Instance Instance;
	Oxr::Session Session;
	Oxr::SessionState SessionState;
	vector<Oxr::Swapchain> ViewSwapchains;
	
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
			throw std::logic_error("Internal Unicorn Error: Either GLX is not cooperating, or Unicorn screwed up.");
		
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
	
	// TODO: Handle Reference Spaces, Create Action Spaces, Attach Action Sets
	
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
	
	const auto views = system.GetViewConfiguration(Oxr::ViewConfigurationType::PrimaryStereo).GetViews();
	mImpl->ViewSwapchains.reserve(views.size());
	for (const auto view : views)
	{
		Oxr::SwapchainCreateInfo swapchainCreateInfo(swapchainFormat.value(), view);
		mImpl->ViewSwapchains.push_back(mImpl->Session.CreateSwapchain(swapchainCreateInfo));
		
		// TODO: Enumerate Swapchain Images
	}
	
	mImpl->Session.Begin(Oxr::ViewConfigurationType::PrimaryStereo);
	
	cout << "Tests Okay." << endl;
}

void OpenxrViewer::InitializeOgre()
{
}

void OpenxrViewer::Update()
{
	while (auto event = mImpl->Instance.PollEvent())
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
				xrStructureTypeToString(mImpl->Instance, event->GetType(), eventTypeString);
				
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
		// TODO: Wait and Begin Frame
		
		if (mImpl->SessionState.GetIsVisible())
		{
			// TODO: Acquire and Wait Swapchain Image, Locate Views, Locate Space
			// TODO: Graphics Work
			// TODO: Release Swapchain Image
		}
		
		// TODO: End Frame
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
