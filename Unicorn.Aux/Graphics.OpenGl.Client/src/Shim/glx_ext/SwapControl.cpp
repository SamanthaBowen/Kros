#include <iostream>

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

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
}
