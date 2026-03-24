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

template <typename T, size_t L>
using constarrayptr = const T(*)[L];

template <typename Matrix>
inline static const Matrix *MatrixArrayCast(const GLfloat *values)
{
	return reinterpret_cast<const Matrix *>(values);
}

inline static auto GetCurrentProgram()
{
	return Context::GetCurrent()->GetShaderLayer()->GetCurrentProgram();
}

extern "C"
{
	void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat2>(value), count, (transpose != GL_FALSE));
	}

	void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat3>(value), count, (transpose != GL_FALSE));
	}

	void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat4>(value), count, (transpose != GL_FALSE));
	}

	// TODO: Remaining glProgramUniformMatrix*
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glUniformMatrix2fv);
DEFINE_PROCEDURE(glUniformMatrix3fv);
DEFINE_PROCEDURE(glUniformMatrix4fv);
