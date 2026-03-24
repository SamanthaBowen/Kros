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

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glVertexPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glVertexPointer)>("glVertexPointer");
		return original(size, type, stride, pointer);
	}

	void glColorPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glColorPointer)>("glColorPointer");
		return original(size, type, stride, pointer);
	}

	void glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexCoordPointer)>("glTexCoordPointer");
		return original(size, type, stride, pointer);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glVertexPointer);
DEFINE_PROCEDURE(glColorPointer);
DEFINE_PROCEDURE(glTexCoordPointer);
