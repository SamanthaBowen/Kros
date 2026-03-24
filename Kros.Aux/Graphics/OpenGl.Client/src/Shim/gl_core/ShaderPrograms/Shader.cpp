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
#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

static inline auto GetShader(GLuint shader)
{
	return GetShaderLayer()->GetShader(shader);
}

inline static void GetString(const basic_string<GLchar> &string, GLsizei bufSize, GLsizei *length, GLchar *output)
{
	bufSize = min(bufSize, GLsizei(string.length()) + 1);
	*length = string.length();

	for (size_t i = 0; i < bufSize - 1; ++i)
		output[i] = string[i];

	if (0 < bufSize)
		output[bufSize - 1] = '\0';
}

extern "C"
{
	GLuint glCreateShader(GLenum shaderType)
	{
		return GetShaderLayer()->CreateShader(shaderType).Id;
	}

	void glDeleteShader(GLuint shader)
	{
		return GetShaderLayer()->DeleteShader(GetShader(shader));
	}

	void glGetShaderiv(GLuint shader, GLenum pname, GLint *params)
	{
		GetShader(shader).GetParameter(pname, *reinterpret_cast<GLint(*)[]>(params));
	}

	void glGetShaderInfoLog(GLuint shader, GLsizei maxLength, GLsizei *length, GLchar *infoLog)
	{
		GetString
		(
			GetShader(shader).GetInfoLog(),
			maxLength,
			length,
			infoLog
		);
	}

	void glGetShaderSource(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *source)
	{
		GetString
		(
			GetShader(shader).GetSource(),
			bufSize,
			length,
			source
		);
	}

	void glShaderSource(GLuint shader, GLsizei count, const GLchar *const *string, const GLint *length)
	{
		vector<basic_string<GLchar>> sources;
		sources.reserve(count);

		if (length)
		{
			for (size_t i = 0; i < count; ++i)
				sources.push_back(basic_string<GLchar>(string[i], length[i]));
		}
		else
		{
			for (size_t i = 0; i < count; ++i)
				sources.push_back(basic_string<GLchar>(string[i]));
		}

		GetShader(shader).SetSource(move(sources));
	}

	void glCompileShader(GLuint shader)
	{
		GetShader(shader).Compile();
	}

	// TODO: glShaderBinary

	void glSpecializeShader
	(
		GLuint shader,
		const GLchar *pEntryPoint,
		GLuint numSpecializationConstants,
		const GLuint *pConstantIndex,
		const GLuint *pConstantValue
	)
	{
		GetShader(shader).Specialize
		(
			basic_string<GLchar>(pEntryPoint),
			numSpecializationConstants,
			as_array(pConstantIndex),
			as_array(pConstantValue)
		);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCreateShader);
DEFINE_PROCEDURE(glDeleteShader);
DEFINE_PROCEDURE(glGetShaderiv);
DEFINE_PROCEDURE(glGetShaderInfoLog);
DEFINE_PROCEDURE(glGetShaderSource);
DEFINE_PROCEDURE(glShaderSource);
DEFINE_PROCEDURE(glCompileShader);
DEFINE_PROCEDURE(glSpecializeShader);
