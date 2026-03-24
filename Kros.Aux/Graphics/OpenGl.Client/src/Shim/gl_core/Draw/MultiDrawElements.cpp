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

#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glMutliDrawElements(GLenum mode, const GLsizei *count, GLenum type, const GLvoid *const *indices, GLsizei drawcount)
	{
		cerr << "glMutliDrawElements not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsBaseVertex(GLenum mode, const GLsizei *count, GLenum type, const GLvoid *const *indices, GLsizei drawcount, const GLint *basevertex)
	{
		cerr << "glMultiDrawElementsBaseVertex not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsIndirect(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride)
	{
		cerr << "glMultiDrawElementsIndirect not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsIndirectCount(GLenum mode, GLenum type, const void *indirect, GLintptr drawcount, GLsizei maxcount, GLsizei stride)
	{
		cerr << "glMultiDrawElementsIndirect not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glMutliDrawElements);
DEFINE_PROCEDURE(glMultiDrawElementsBaseVertex);
DEFINE_PROCEDURE(glMultiDrawElementsIndirect);
DEFINE_PROCEDURE(glMultiDrawElementsIndirectCount);
