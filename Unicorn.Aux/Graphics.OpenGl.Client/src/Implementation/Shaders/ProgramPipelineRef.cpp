#include "ProgramPipelineRef.hpp"

#include <iostream>

#include "Originals/gl_core/ProgramPipeline.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ProgramPipelineRef::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramPipelineiv(Id, pname, &param);
			break;
	}
}

void ProgramPipelineRef::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		default:
			Originals::gl_core::GetProgramPipelineiv(Id, pname, &param[0]);
			break;
	}
}

basic_string<GLchar> ProgramPipelineRef::GetInfoLog()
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

void ProgramPipelineRef::UseStages(GLbitfield stages, ProgramRef program)
{
	Originals::gl_core::UseProgramStages(Id, stages, program.Id);
}

void ProgramPipelineRef::Validate()
{
	Originals::gl_core::ValidateProgramPipeline(Id);
}
