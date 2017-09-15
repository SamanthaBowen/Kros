#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core/Texture.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: glTexSubImage* Varients

	void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *data)
	{
		Originals::gl_core::TexSubImage2D(target, level, xoffset, yoffset, width, height, format, type, data);
	}

	void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *data)
	{
		Originals::gl_core::TexSubImage3D(target, level, xoffset, yoffset, zoffset, width, height, depth, format, type, data);
	}

	// TODO: glCompressedTexSubImage* Varients

	void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		Originals::gl_core::CompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data);
	}

	void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		Originals::gl_core::CompressedTexSubImage2D(target, level, xoffset, yoffset, width, height, format, imageSize, data);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexSubImage2D);
DEFINE_PROCEDURE(glTexSubImage3D);
DEFINE_PROCEDURE(glCompressedTexSubImage2D);
DEFINE_PROCEDURE(glCompressedTexSubImage3D);
