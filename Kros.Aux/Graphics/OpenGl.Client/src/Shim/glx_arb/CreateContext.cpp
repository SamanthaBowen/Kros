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

#include "Implementation/ProcedureMap.hpp"

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLXContext glXCreateContextAttribsARB(Display *dpy, GLXFBConfig config, GLXContext share_context, Bool direct, const int *attrib_list)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXCreateContextAttribsARB)>("glXCreateContextAttribsARB");

		cout << "Called glXCreateContextAttribsARB." << endl;
		return original(dpy, config, share_context, direct, attrib_list);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

//DEFINE_PROCEDURE(glXCreateContextAttribsARB);
