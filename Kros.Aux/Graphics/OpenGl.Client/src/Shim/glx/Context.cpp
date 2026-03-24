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

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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

		if (auto context = Context::GetCurrent())
		{
			delete context;
			Context::SetCurrent(nullptr);
		}
	}

	GLXContext glXGetCurrentContext()
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetCurrentContext)>("glXGetCurrentContext");

		cout << "Called glXGetCurrentContext." << endl;
		return original();
	}

	Bool glXMakeCurrent(Display *dpy, GLXDrawable drawable, GLXContext ctx)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXMakeCurrent)>("glXMakeCurrent");

		cout << "Calling glXMakeCurrent." << endl;

		auto result = original(dpy, drawable, ctx);

		if (!Context::HasCurrent())
			Context::SetCurrent(new Context());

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

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXCreateContext);
DEFINE_PROCEDURE(glXDestroyContext);
DEFINE_PROCEDURE(glXGetCurrentContext);
DEFINE_PROCEDURE(glXMakeCurrent);
DEFINE_PROCEDURE(glXWaitGL);
DEFINE_PROCEDURE(glXWaitX);
