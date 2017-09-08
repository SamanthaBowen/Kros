#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLXContext glXCreateContext(Display *dpy, XVisualInfo *vis, GLXContext shareList, Bool direct)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXCreateContext)>("glXCreateContext");

		cout << "Called glXCreateContext." << endl;
		return original(dpy, vis, shareList, direct);
	}

	void glXDestroyContext(Display *dpy, GLXContext ctx)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXDestroyContext)>("glXDestroyContext");

		cout << "Called glXDestroyContext." << endl;
		return original(dpy, ctx);
	}

	Bool glXMakeCurrent(Display *dpy, GLXDrawable drawable, GLXContext ctx)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXMakeCurrent)>("glXMakeCurrent");

		cout << "Called glXMakeCurrent." << endl;
		return original(dpy, drawable, ctx);
	}

	void glXWaitGL()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXWaitGL)>("glXWaitGL");

		cout << "Called glXWaitGL." << endl;
		return original();
	}

	void glXWaitX()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXWaitX)>("glXWaitX");

		cout << "Called glXWaitX." << endl;
		return original();
	}
}
