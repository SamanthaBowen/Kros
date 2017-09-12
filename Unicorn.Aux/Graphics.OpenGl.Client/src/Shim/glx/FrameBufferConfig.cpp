#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLXFBConfig *glXChooseFBConfig(Display *dpy, int screen, const int *attrib_list, int *nelements)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXChooseFBConfig)>("glXChooseFBConfig");

		cout << "Called glXChooseFBConfig." << endl;
		return original(dpy, screen, attrib_list, nelements);
	}

	GLXFBConfig *glXGetFBConfigs(Display *dpy, int screen, int *nelements)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetFBConfigs)>("glXGetFBConfigs");

		cout << "Called glXGetFBConfigs." << endl;
		return original(dpy, screen, nelements);
	}

	int glXGetFBConfigAttrib(Display *dpy, GLXFBConfig config, int attribute, int *value)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetFBConfigAttrib)>("glXGetFBConfigAttrib");
		return original(dpy, config, attribute, value);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXChooseFBConfig);
DEFINE_PROCEDURE(glXGetFBConfigs);
DEFINE_PROCEDURE(glXGetFBConfigAttrib);
