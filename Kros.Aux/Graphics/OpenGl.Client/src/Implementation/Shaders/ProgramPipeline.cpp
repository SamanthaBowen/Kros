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

#include "ProgramPipeline.hpp"

#include <iostream>
#include "Originals/gl_core/ProgramPipeline.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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
