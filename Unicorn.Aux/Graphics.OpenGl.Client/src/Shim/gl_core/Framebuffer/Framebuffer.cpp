#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Implementation/Context.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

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

	GLenum glCheckFramebufferStatus(GLenum target)
	{
		return Originals::gl_core::CheckFramebufferStatus(target);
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

	void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)
	{
		if (Context::CurrentContext->GetCurrentDrawFramebuffer() == 0)
			cout << "glBlitFramebuffer called on Framebuffer 0." << endl;

		Originals::gl_core::BlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY1, dstX1, dstY1, mask, filter);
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
DEFINE_PROCEDURE(glCheckFramebufferStatus);
DEFINE_PROCEDURE(glFramebufferTexture);
DEFINE_PROCEDURE(glFramebufferTexture1D);
DEFINE_PROCEDURE(glFramebufferTexture2D);
DEFINE_PROCEDURE(glFramebufferTexture3D);
DEFINE_PROCEDURE(glBlitFramebuffer);
DEFINE_PROCEDURE(glReadBuffer);
DEFINE_PROCEDURE(glDrawBuffer);
