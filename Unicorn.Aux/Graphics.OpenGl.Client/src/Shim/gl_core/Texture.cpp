#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenTextures(GLsizei n, GLuint *textures)
	{
		Originals::gl_core::GenTextures(n, textures);
	}

	void glDeleteTextures(GLsizei n, const GLuint *textures)
	{
		Originals::gl_core::DeleteTextures(n, textures);
	}

	void glBindTexture(GLenum target, GLuint texture)
	{
		Originals::gl_core::BindTexture(target, texture);
	}

	void glActiveTexture(GLuint texture)
	{
		Originals::gl_core::ActiveTexture(texture);
	}

	// TODO: glTexImage*Multisample Variants

	void glTexImage1D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		Originals::gl_core::TexImage1D(target, level, internalFormat, width, border, format, type, data);
	}

	void glTexImage2D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		Originals::gl_core::TexImage2D(target, level, internalFormat, width, height, border, format, type, data);
	}

	void glTexImage3D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		Originals::gl_core::TexImage3D(target, level, internalFormat, width, height, depth, border, format, type, data);
	}

	void glTexParameterf(GLenum target, GLenum pname, GLfloat param)
	{
		Originals::gl_core::TexParameterf(target, pname, param);
	}

	void glTexParameteri(GLenum target, GLenum pname, GLint param)
	{
		Originals::gl_core::TexParameteri(target, pname, param);
	}

	void glPixelStoref(GLenum pname, GLfloat param)
	{
		Originals::gl_core::PixelStoref(pname, param);
	}

	void glPixelStorei(GLenum pname, GLint param)
	{
		Originals::gl_core::PixelStorei(pname, param);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenTextures);
DEFINE_PROCEDURE(glDeleteTextures);
DEFINE_PROCEDURE(glBindTexture);
DEFINE_PROCEDURE(glActiveTexture);
DEFINE_PROCEDURE(glTexImage2D);
DEFINE_PROCEDURE(glTexParameterf);
DEFINE_PROCEDURE(glTexParameteri);
DEFINE_PROCEDURE(glPixelStoref);
DEFINE_PROCEDURE(glPixelStorei);
