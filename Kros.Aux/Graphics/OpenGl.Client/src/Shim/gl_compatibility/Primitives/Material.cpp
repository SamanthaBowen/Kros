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
	void glGetMaterialfv(GLenum face, GLenum pname, GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetMaterialfv)>("glGetMaterialfv");
		return original(face, pname, params);
	}

	void glGetMaterialiv(GLenum face, GLenum pname, GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetMaterialiv)>("glGetMaterialiv");
		return original(face, pname, params);
	}

	void glMaterialf(GLenum face, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialf)>("glMaterialf");
		return original(face, pname, param);
	}

	void glMateriali(GLenum face, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMateriali)>("glMateriali");
		return original(face, pname, param);
	}

	void glMaterialfv(GLenum face, GLenum pname, const GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialfv)>("glMaterialfv");
		return original(face, pname, params);
	}

	void glMaterialiv(GLenum face, GLenum pname, const GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glMaterialiv)>( "glMaterialiv");
		return original(face, pname, params);
	}
}
