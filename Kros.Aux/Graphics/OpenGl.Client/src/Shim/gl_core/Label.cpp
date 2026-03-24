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

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline auto GetObject(GLenum identifier, GLuint name)
{
	return GetContext()->GetObject(identifier, name);
}

static inline auto GetObject(const void *ptr)
{
	return GetContext()->GetObject(ptr);
}

extern "C"
{
	void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, char *label)
	{
		GetObject(identifier, name).GetLabel(bufSize, length, label);
	}

	void glGetObjectPtrLabel(const void *ptr, GLsizei bufSize, GLsizei *length, char *label)
	{
		GetObject(ptr).GetLabel(bufSize, length, label);
	}

	void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const char *label)
	{
		GetObject(identifier, name).SetLabel(length, label);
	}

	void glObjectPtrLabel(const void *ptr, GLsizei length, const char *label)
	{
		GetObject(ptr).SetLabel(length, label);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetObjectLabel);
DEFINE_PROCEDURE(glGetObjectPtrLabel);
DEFINE_PROCEDURE(glObjectLabel);
DEFINE_PROCEDURE(glObjectPtrLabel);
