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
	XVisualInfo *glXChooseVisual(Display *dpy, int screen, int *attribList)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXChooseVisual)>("glXChooseVisual");
		return original(dpy, screen, attribList);
	}

	XVisualInfo *glXGetVisualFromFBConfig(Display *dpy, GLXFBConfig config)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetVisualFromFBConfig)>("glXGetVisualFromFBConfig");
		return original(dpy, config);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXChooseVisual);
DEFINE_PROCEDURE(glXGetVisualFromFBConfig);
