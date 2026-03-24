/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <iostream>
#include <type_traits>
#include <GL/glx.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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

		cout << "Called glXQueryExtensionsString." << endl;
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

		if (auto procedure = ProcedureMap::GetInstance().Get<void()>(string(reinterpret_cast<const char *>(procName))))
			return procedure;
		else
		{
			cout << "Shim Lookup for \"" << procName << "\" failed, falling back to original glXGetProcAddress." << endl;
			return original(procName);
		}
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

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXQueryExtension);
DEFINE_PROCEDURE(glXQueryExtensionsString);
DEFINE_PROCEDURE(glXQueryVersion);
//DEFINE_PROCEDURE(glXGetProcAddress);
DEFINE_PROCEDURE(glXGetClientString);
DEFINE_PROCEDURE(glXCreateWindow);
