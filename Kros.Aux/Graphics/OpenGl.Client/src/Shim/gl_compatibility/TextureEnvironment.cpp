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
	void glGetTexEnvfv(GLenum target, GLenum pname, GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetTexEnvfv)>("glGetTexEnvfv");
		original(target, pname, params);
	}

	void glGetTexEnviv(GLenum target, GLenum pname, GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetTexEnviv)>("glGetTexEnviv");
		original(target, pname, params);
	}

	void glTexEnvf(GLenum target, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexEnvf)>("glTexEnvf");
		original(target, pname, param);
	}

	void glTexEnvi(GLenum target, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexEnvi)>("glTexEnvi");
		original(target, pname, param);
	}
}
