#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/Context.hpp"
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

		cout << "Calling glXDestroyContext." << endl;

		original(dpy, ctx);

		if (Context::CurrentContext)
		{
			delete Context::CurrentContext;
			Context::CurrentContext = nullptr;
		}
	}

	Bool glXMakeCurrent(Display *dpy, GLXDrawable drawable, GLXContext ctx)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXMakeCurrent)>("glXMakeCurrent");

		cout << "Calling glXMakeCurrent." << endl;

		auto result = original(dpy, drawable, ctx);
		Context::CurrentContext = new Context();
		return result;
	}

	void glXWaitGL()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXWaitGL)>("glXWaitGL");
		return original();
	}

	void glXWaitX()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXWaitX)>("glXWaitX");
		return original();
	}
}
