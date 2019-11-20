#include "OpenxrViewer.hpp"

#include <openxr/openxr.h>
#include <OgreRenderWindow.h>

#include <Unicorn/Xr/Light.hpp>

#define XR_USE_GRAPHICS_API_OPENGL
#define XR_USE_PLATFORM_XLIB
#include <GL/glx.h>
#include <X11/Xlib.h>
#include <openxr/openxr_platform.h>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Xr;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;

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

OpenxrViewer::OpenxrViewer
(
	Ogre::RenderWindow *monoWindow,
	Xr::Geolocation::Earth *earth
) :
	SimulatorViewer("OpenXR Simulator Viewer", earth)
{
	AddChild(make_unique<Light>());
	
	const auto graphicsBinding = GetOpenglXlibGraphicsBinding(monoWindow);
	
	// TODO: OpenXR stuff.
	
	cout << "OpenXR and GLX stuff hasn't broken yet." << endl;
	
	InitializeOgre();
	
	cout << "But OpenXR viewer is not yet fully implemented." << endl;
	exit(0);
}

OpenxrViewer::~OpenxrViewer()
{
}

void OpenxrViewer::InitializeOgre()
{
}

void OpenxrViewer::Update()
{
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
