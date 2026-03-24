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
	GLXFBConfig *glXChooseFBConfig(Display *dpy, int screen, const int *attrib_list, int *nelements)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXChooseFBConfig)>("glXChooseFBConfig");

		cout << "Called glXChooseFBConfig." << endl;
		return original(dpy, screen, attrib_list, nelements);
	}

	GLXFBConfig *glXGetFBConfigs(Display *dpy, int screen, int *nelements)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetFBConfigs)>("glXGetFBConfigs");

		cout << "Called glXGetFBConfigs." << endl;
		return original(dpy, screen, nelements);
	}

	int glXGetFBConfigAttrib(Display *dpy, GLXFBConfig config, int attribute, int *value)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetFBConfigAttrib)>("glXGetFBConfigAttrib");
		return original(dpy, config, attribute, value);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glXChooseFBConfig);
DEFINE_PROCEDURE(glXGetFBConfigs);
DEFINE_PROCEDURE(glXGetFBConfigAttrib);
