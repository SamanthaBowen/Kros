#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Implementation/Context.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenFramebuffers(GLsizei n, GLuint *ids)
	{
		Originals::gl_core::GenFramebuffers(n, ids);
	}

	void glDeleteFramebuffers(GLsizei n, const GLuint *framebuffers)
	{
		Originals::gl_core::DeleteFramebuffers(n, framebuffers);
	}

	void glBindFramebuffer(GLenum target, GLuint framebuffer)
	{
		switch (target)
		{
			case GL_DRAW_FRAMEBUFFER:
				Context::CurrentContext->SetCurrentDrawFramebuffer(framebuffer);
				break;
			case GL_READ_FRAMEBUFFER:
				Context::CurrentContext->SetCurrentReadFramebuffer(framebuffer);
				break;
			case GL_FRAMEBUFFER:
				Context::CurrentContext->SetCurrentFramebuffer(framebuffer);
				break;
			default:
				Originals::gl_core::BindFramebuffer(target, framebuffer);
		}
	}

	void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level)
	{
		Originals::gl_core::FramebufferTexture(target, attachment, texture, level);
	}

	void glFramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		Originals::gl_core::FramebufferTexture1D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		Originals::gl_core::FramebufferTexture2D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint layer)
	{
		Originals::gl_core::FramebufferTexture3D(target, attachment, textarget, texture, level, layer);
	}

	void glReadBuffer(GLenum mode)
	{
		Originals::gl_core::ReadBuffer(mode);
	}

	void glDrawBuffer(GLenum mode)
	{
		Originals::gl_core::DrawBuffer(mode);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenFramebuffers);
DEFINE_PROCEDURE(glDeleteFramebuffers);
DEFINE_PROCEDURE(glBindFramebuffer);
DEFINE_PROCEDURE(glFramebufferTexture2D);
DEFINE_PROCEDURE(glReadBuffer);
DEFINE_PROCEDURE(glDrawBuffer);
