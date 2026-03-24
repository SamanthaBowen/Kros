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

extern "C"
{
	void glDrawArrays(GLenum mode, GLint first, GLsizei count)
	{
		GetContext()->DrawArrays(mode, first, count);
	}

	void glDrawArraysIndirect(GLenum mode, const void *indirect)
	{
		cerr << "glDrawArraysIndirect not supported." << endl;
		std::terminate();
	}

	void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei primcount)
	{
		glDrawArraysInstancedBaseInstance(mode, first, count, primcount, 0);
	}

	void glDrawArraysInstancedBaseInstance(GLenum mode, GLint first, GLsizei count, GLsizei primcount, GLuint baseinstance)
	{
		GetContext()->DrawArrayInstances(mode, first, count, baseinstance, primcount);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawArrays);
DEFINE_PROCEDURE(glDrawArraysIndirect);
DEFINE_PROCEDURE(glDrawArraysInstanced);
DEFINE_PROCEDURE(glDrawArraysInstancedBaseInstance);
