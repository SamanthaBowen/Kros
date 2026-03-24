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
#include <GL/glext.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glLabelObjectEXT(GLenum type, GLuint object, GLsizei length, const char *label)
	{
		switch (type)
		{
			case GL_BUFFER_OBJECT_EXT:
				glObjectLabel(GL_BUFFER, object, length, label);
				break;
			case GL_SHADER_OBJECT_EXT:
				glObjectLabel(GL_SHADER, object, length, label);
				break;
			case GL_PROGRAM_OBJECT_EXT:
				glObjectLabel(GL_PROGRAM, object, length, label);
				break;
			case GL_VERTEX_ARRAY_OBJECT_EXT:
				glObjectLabel(GL_VERTEX_ARRAY, object, length, label);
				break;
			case GL_QUERY_OBJECT_EXT:
				glObjectLabel(GL_QUERY, object, length, label);
				break;
			case GL_PROGRAM_PIPELINE_OBJECT_EXT:
				glObjectLabel(GL_PROGRAM_PIPELINE, object, length, label);
				break;
			// TODO: default: Push Error
		}
	}

	void glGetObjectLabelEXT(GLenum type, GLuint object, GLsizei bufSize, GLsizei *length, char *label)
	{
		switch (type)
		{
			case GL_BUFFER_OBJECT_EXT:
				glGetObjectLabel(GL_BUFFER, object, bufSize, length, label);
				break;
			case GL_SHADER_OBJECT_EXT:
				glGetObjectLabel(GL_SHADER, object, bufSize, length, label);
				break;
			case GL_PROGRAM_OBJECT_EXT:
				glGetObjectLabel(GL_PROGRAM, object, bufSize, length, label);
				break;
			case GL_VERTEX_ARRAY_OBJECT_EXT:
				glGetObjectLabel(GL_VERTEX_ARRAY, object, bufSize, length, label);
				break;
			case GL_QUERY_OBJECT_EXT:
				glGetObjectLabel(GL_QUERY, object, bufSize, length, label);
				break;
			case GL_PROGRAM_PIPELINE_OBJECT_EXT:
				glGetObjectLabel(GL_PROGRAM_PIPELINE, object, bufSize, length, label);
				break;
			// TODO: default: Push Error
		}
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glLabelObjectEXT);
DEFINE_PROCEDURE(glGetObjectLabelEXT);
