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

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXSwapIntervalEXT);
DEFINE_PROCEDURE(glXSwapIntervalSGI);
