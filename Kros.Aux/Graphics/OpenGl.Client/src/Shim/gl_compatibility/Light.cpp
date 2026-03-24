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
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGetLightfv(GLenum light, GLenum pname, GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetLightfv)>("glGetLightfv");
		original(light, pname, params);
	}

	void glGetLightiv(GLenum light, GLenum pname, GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetLightiv)>("glGetLightiv");
		original(light, pname, params);
	}

	void glLightf(GLenum light, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightf)>("glLightf");
		original(light, pname, param);
	}

	void glLighti(GLenum light, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLighti)>("glLighti");
		original(light, pname, param);
	}

	void glLightfv(GLenum light, GLenum pname, const GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightfv)>("glLightfv");
		original(light, pname, params);
	}

	void glLightiv(GLenum light, GLenum pname, const GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glLightiv)>("glLightiv");
		original(light, pname, params);
	}
}
