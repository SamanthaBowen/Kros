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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#include <algorithm>
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

static inline auto GetProgramPipeline(GLuint programPipeline)
{
	return GetShaderLayer()->GetProgramPipeline(programPipeline);
}

static inline auto GetProgram(GLuint program)
{
	return GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glGenProgramPipelines(GLsizei n, GLuint *pipelines)
	{
		GetShaderLayer()->CreateProgramPipelines(n, as_array(pipelines));
	}

	void glDeleteProgramPipelines(GLsizei n, const GLuint *pipelines)
	{
		GetShaderLayer()->DeleteProgramPipelines(array_view(pipelines, n));
	}

	void glBindProgramPipeline(GLuint pipeline)
	{
		GetShaderLayer()->BindProgramPipeline(GetProgramPipeline(pipeline));
	}

	// TODO: glActiveShaderProgram

	void glGetProgramPipelineiv(GLuint pipeline, GLenum pname, GLint *params)
	{
		GetProgramPipeline(pipeline).GetParameter(pname, as_array(params));
	}

	void glGetProgramPipelineInfoLog(GLuint pipeline, GLsizei bufSize, GLsizei *length, GLchar *infoLog)
	{
		auto infoLogStr = GetProgramPipeline(pipeline).GetInfoLog();

		bufSize = min(bufSize, GLsizei(infoLogStr.size() + 1));
		*length = bufSize;

		for (GLsizei i = 0; i < bufSize; ++i)
			infoLog[i] = infoLogStr[i];
	}

	void glUseProgramStages(GLuint pipeline, GLbitfield stages, GLuint program)
	{
		GetProgramPipeline(pipeline).UseStages(stages, GetProgram(program));
	}

	void glValidateProgramPipeline(GLuint pipeline)
	{
		GetProgramPipeline(pipeline).Validate();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenProgramPipelines);
DEFINE_PROCEDURE(glDeleteProgramPipelines);
DEFINE_PROCEDURE(glBindProgramPipeline);
DEFINE_PROCEDURE(glGetProgramPipelineiv);
DEFINE_PROCEDURE(glGetProgramPipelineInfoLog);
DEFINE_PROCEDURE(glUseProgramStages);
DEFINE_PROCEDURE(glValidateProgramPipeline);
