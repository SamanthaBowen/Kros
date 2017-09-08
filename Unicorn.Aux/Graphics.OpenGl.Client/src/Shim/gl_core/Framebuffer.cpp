#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenFramebuffers(GLsizei n, GLuint *ids)
	{
		Originals::gl_core::GenFramebuffers(n, ids);
	}

	void glBindFramebuffer(GLenum target, GLuint framebuffer)
	{
		Originals::gl_core::BindFramebuffer(target, framebuffer);
	}

	// TODO: glFramebufferTexture* variants

	void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		Originals::gl_core::FramebufferTexture2D(target, attachment, textarget, texture, level);
	}

	void glReadBuffer(GLenum mode)
	{
		Originals::gl_core::ReadBuffer(mode);
	}

	void glDrawBuffer(GLenum mode)
	{
		Originals::gl_core::DrawBuffer(mode);
	}

	void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *data)
	{
		Originals::gl_core::ReadPixels(x, y, width, height, format, type, data);
	}
}
