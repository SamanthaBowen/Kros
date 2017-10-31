#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#include <algorithm>
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline ProgramPipelineRef GetProgramPipeline(GLuint programPipeline)
{
	return Context::CurrentContext->GetShaderLayer()->GetProgramPipeline(programPipeline);
}

static inline ProgramRef GetProgram(GLuint program)
{
	return Context::CurrentContext->GetShaderLayer()->GetProgram(program);
}

template <typename T>
inline static auto ArrayCast(const T *values)
{
	return reinterpret_cast<const T(*)[]>(values);
}

template <typename T>
inline static auto ArrayCast(T *values)
{
	return reinterpret_cast<T(*)[]>(values);
}

extern "C"
{
	void glGenProgramPipelines(GLsizei n, GLuint *pipelines)
	{
		Context::CurrentContext->GetShaderLayer()->CreateProgramPipelines(n, *ArrayCast(pipelines));
	}

	void glDeleteProgramPipelines(GLsizei n, const GLuint *pipelines)
	{
		Context::CurrentContext->GetShaderLayer()->DeleteProgramPipelines(array_view(pipelines, n));
	}

	void glBindProgramPipeline(GLuint pipeline)
	{
		Context::CurrentContext->GetShaderLayer()->BindProgramPipeline(GetProgramPipeline(pipeline));
	}

	// TODO: glActiveShaderProgram

	void glGetProgramPipelineiv(GLuint pipeline, GLenum pname, GLint *params)
	{
		GetProgramPipeline(pipeline).GetParameter(pname, *ArrayCast(params));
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

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenProgramPipelines);
DEFINE_PROCEDURE(glDeleteProgramPipelines);
DEFINE_PROCEDURE(glBindProgramPipeline);
DEFINE_PROCEDURE(glGetProgramPipelineiv);
DEFINE_PROCEDURE(glGetProgramPipelineInfoLog);
DEFINE_PROCEDURE(glUseProgramStages);
DEFINE_PROCEDURE(glValidateProgramPipeline);
