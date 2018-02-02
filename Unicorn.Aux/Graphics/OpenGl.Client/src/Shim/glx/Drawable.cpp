#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLXDrawable glXGetCurrentDrawable()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetCurrentDrawable)>("glXGetCurrentDrawable");
		return original();
	}

	void glXQueryDrawable(Display *dpy, GLXDrawable drawable, int attribute, unsigned int *value)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXQueryDrawable)>("glXQueryDrawable");
		return original(dpy, drawable, attribute, value);
	}

	void glXSwapBuffers(Display *dpy, GLXDrawable drawable)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXSwapBuffers)>("glXSwapBuffers");
		return original(dpy, drawable);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXGetCurrentDrawable);
DEFINE_PROCEDURE(glXQueryDrawable);
DEFINE_PROCEDURE(glXSwapBuffers);
