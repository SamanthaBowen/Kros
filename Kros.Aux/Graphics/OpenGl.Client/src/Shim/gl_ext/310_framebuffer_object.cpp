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

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenFramebuffersEXT(GLsizei n, GLuint *ids)
	{
		glGenFramebuffers(n, ids);
	}

	void glDeleteFramebuffersEXT(GLsizei n, const GLuint *framebuffers)
	{
		glDeleteFramebuffers(n, framebuffers);
	}

	void glBindFramebufferEXT(GLenum target, GLuint framebuffer)
	{
		glBindFramebuffer(target, framebuffer);
	}

	// TODO: glFramebufferTexture<N>DEXT...

	void glFramebufferTexture1DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		glFramebufferTexture1D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture2DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		glFramebufferTexture2D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture3DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset)
	{
		glFramebufferTexture3D(target, attachment, textarget, texture, level, zoffset);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenFramebuffersEXT);
DEFINE_PROCEDURE(glDeleteFramebuffersEXT);
DEFINE_PROCEDURE(glBindFramebufferEXT);
DEFINE_PROCEDURE(glFramebufferTexture2DEXT);
