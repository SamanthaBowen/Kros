#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	XVisualInfo *glXChooseVisual(Display *dpy, int screen, int *attribList)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXChooseVisual)>("glXChooseVisual");

		cout << "Called glXChooseVisual." << endl;
		return original(dpy, screen, attribList);
	}

	XVisualInfo *glXGetVisualFromFBConfig(Display *dpy, GLXFBConfig config)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetVisualFromFBConfig)>("glXGetVisualFromFBConfig");

		cout << "Called glXGetVisualFromFBConfig." << endl;
		return original(dpy, config);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXChooseVisual);
DEFINE_PROCEDURE(glXGetVisualFromFBConfig);
