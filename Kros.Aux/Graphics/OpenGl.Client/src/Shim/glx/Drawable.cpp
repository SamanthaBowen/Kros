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

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXGetCurrentDrawable);
DEFINE_PROCEDURE(glXQueryDrawable);
DEFINE_PROCEDURE(glXSwapBuffers);
