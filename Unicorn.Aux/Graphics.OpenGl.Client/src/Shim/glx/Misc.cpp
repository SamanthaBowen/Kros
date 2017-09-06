#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	Bool glXQueryExtension(Display *dpy, int *errorBase, int *eventBase)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXQueryExtension)>("glXQueryExtension");

		cout << "Called glXQueryExtension." << endl;
		return original(dpy, errorBase, eventBase);
	}

	const char *glXQueryExtensionsString(Display *dpy, int screen)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXQueryExtensionsString)>("glXQueryExtensionsString");
		return original(dpy, screen);
	}

	Bool glXQueryVersion(Display *dpy, int *major, int *minor)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXQueryVersion)>("glXQueryVersion");

		cout << "Called glXQueryVersion." << endl;
		return original(dpy, major, minor);
	}

	add_pointer_t<void()> glXGetProcAddress(const GLubyte *procName)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetProcAddress)>("glXGetProcAddress");

		cout << "Called glXGetProcAddress." << endl;
		return original(procName);
	}

	const char *glXGetClientString(Display *dpy, int name)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetClientString)>("glXGetClientString");

		cout << "Called glXGetClientString." << endl;
		return original(dpy, name);
	}

	GLXWindow glXCreateWindow(Display *dpy, GLXFBConfig config, Window win, const int *attrib_list)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXCreateWindow)>("glXCreateWindow");

		cout << "Called glXCreateWindow." << endl;
		return original(dpy, config, win, attrib_list);
	}
}
