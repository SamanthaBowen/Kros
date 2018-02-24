#include <iostream>

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glXSwapIntervalEXT(Display *dpy, GLXDrawable drawable, int interval)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXSwapIntervalEXT)>("glXSwapIntervalEXT");
		original(dpy, drawable, interval);
	}

	int glXSwapIntervalSGI(int interval)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXSwapIntervalSGI)>("glXSwapIntervalSGI");
		return original(interval);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXSwapIntervalEXT);
DEFINE_PROCEDURE(glXSwapIntervalSGI);
