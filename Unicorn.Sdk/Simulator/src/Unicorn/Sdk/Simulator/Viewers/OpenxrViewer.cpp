#include "OpenxrViewer.hpp"

#include <openxr/openxr.h>
#include <X11/Xlib.h>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Viewers;

OpenxrViewer::OpenxrViewer
(
	Ogre::RenderWindow *monoWindow,
	Xr::Geolocation::Earth *earth
) :
	SimulatorViewer("OpenXR Simulator Viewer", earth)
{
	//AddChild(make_unique<Light>());
	
	/*
	GLXDrawable glxWindow;
	XDisplay xDisplay;
	GLXContext glxContext;
	
	mWindow->getCustomAttribute("WINDOW", &glxWindow);
	mWindow->getCustomAttribute("DISPLAY" <or> "XDISPLAY", &xDisplay);
	mWindow->getCustomAttribute("GLXCONTEXT", &GLXContext);
	
	uint32_t visualId = XVisualIDFromVisual(XGetWindowAttributes(xDisplay, glxWindow, &return).visual);
	
	XID glxFbConfigId;
	glXQueryDrawable(xDisplay, glxWindow, GLX_FBCONFIG_ID, &glxFbConfigId);
	
	// TODO: Get Screen and stuff?
	
	GLXFBConfig glxFbConfig = glXChooseFBConfig(xDisplay, ?screen, { GLX_FBCONFIG_ID, None }, { glxFbConfigId, None });
	*/
	
	// TODO: OpenXR stuff.
	
	InitializeOgre();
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
