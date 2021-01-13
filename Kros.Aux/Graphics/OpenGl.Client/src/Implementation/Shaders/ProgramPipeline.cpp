#include "ProgramPipeline.hpp"

#include <iostream>
#include "Originals/gl_core/ProgramPipeline.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ProgramPipeline::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramPipelineiv(Id, pname, &param);
			break;
	}
}

void ProgramPipeline::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramPipelineiv(Id, pname, &param[0]);
			break;
	}
}

basic_string<GLchar> ProgramPipeline::GetInfoLog()
{
	// TODO: Custom Implementation

	GLint infoLogSize;
	GetParameter(GL_INFO_LOG_LENGTH, infoLogSize);

	basic_string<GLchar> infoLog;
	infoLog.reserve(infoLogSize);

	GLint infoLogSizeOut;
	Originals::gl_core::GetProgramPipelineInfoLog(Id, infoLogSize, &infoLogSizeOut, infoLog.data());

	// Remove extra null terminator.
	infoLog.pop_back();
	return infoLog;
}

void ProgramPipeline::UseStages(GLbitfield stages, Program program)
{
	Originals::gl_core::UseProgramStages(Id, stages, program.Id);
}

void ProgramPipeline::Validate()
{
	Originals::gl_core::ValidateProgramPipeline(Id);
}
