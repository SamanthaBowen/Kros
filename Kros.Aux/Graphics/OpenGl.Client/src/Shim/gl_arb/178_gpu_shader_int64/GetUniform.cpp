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

#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

static inline auto GetProgram(GLuint program)
{
	return GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glGetUniformi64vARB(GLuint program, GLint location, GLint64 *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetUniformui64vARB(GLuint program, GLint location, GLuint64 *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetnUniformi64vARB(GLuint program, GLint location, GLsizei bufSize, GLint64 *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	void glGetnUniformui64vARB(GLuint program, GLint location, GLsizei bufSize, GLuint64 *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetUniformi64vARB);
DEFINE_PROCEDURE(glGetUniformui64vARB);
DEFINE_PROCEDURE(glGetnUniformi64vARB);
DEFINE_PROCEDURE(glGetnUniformui64vARB);
