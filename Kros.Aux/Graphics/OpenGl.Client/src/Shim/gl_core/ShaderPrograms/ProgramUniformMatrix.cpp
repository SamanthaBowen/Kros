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
#include <glm/glm.hpp>

using namespace std;
using namespace glm;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

template <typename Matrix>
inline static const Matrix *MatrixArrayCast(const GLfloat *values)
{
	return reinterpret_cast<const Matrix *>(values);
}

inline static auto GetProgram(GLuint program)
{
	return Context::GetCurrent()->GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat2>(value), count, (transpose != GL_FALSE));
	}

	void glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat3>(value), count, (transpose != GL_FALSE));
	}

	void glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat4>(value), count, (transpose != GL_FALSE));
	}

	// TODO: Remaining glProgramUniformMatrix*
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glProgramUniformMatrix2fv);
DEFINE_PROCEDURE(glProgramUniformMatrix3fv);
DEFINE_PROCEDURE(glProgramUniformMatrix4fv);
