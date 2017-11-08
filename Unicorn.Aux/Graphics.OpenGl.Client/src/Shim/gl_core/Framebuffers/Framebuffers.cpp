#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Implementation/Context.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
using type = T;

template <typename T>
inline static auto ArrayCast(T *values)
{
	return reinterpret_cast<T(*)[]>(values);
}

static inline FramebufferLayer *GetFramebufferLayer()
{
	return Context::GetCurrent()->GetFramebufferLayer();
}

extern "C"
{
	void glGenFramebuffers(GLsizei n, GLuint *ids)
	{
		GetFramebufferLayer()->Create(n, *ArrayCast(ids));
	}

	void glDeleteFramebuffers(GLsizei n, const GLuint *framebuffers)
	{
		GetFramebufferLayer()->Delete(array_view(framebuffers, n));
	}

	void glBindFramebuffer(GLenum target, GLuint framebuffer)
	{
		auto framebufferRef = GetFramebufferLayer()->GetFramebuffer(framebuffer);

		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->SetCurrentFramebuffer(framebufferRef);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).SetCurrent(framebufferRef);
				break;
		}
	}

	GLenum glCheckFramebufferStatus(GLenum target)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				return GetFramebufferLayer()->GetDrawFramebufferTarget().CheckStatus();
			default:
				return GetFramebufferLayer()->GetFramebufferTarget(target).CheckStatus();
		}
	}

	void glFramebufferTexture(GLenum target, GLenum attachment, GLuint texture, GLint level)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture(attachment, texture, level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture(attachment, texture, level);
				break;
		}
	}

	void glFramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture1D(attachment, textarget, texture, level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture1D(attachment, textarget, texture, level);
				break;
		}
	}

	void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture2D(attachment, textarget, texture, level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture2D(attachment, textarget, texture, level);
				break;
		}
	}

	void glFramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint layer)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture3D(attachment, textarget, texture, level, layer);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture3D(attachment, textarget, texture, level, layer);
				break;
		}
	}

	void glBlitFramebuffer(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter)
	{
		if (GetFramebufferLayer()->GetCurrentDrawFramebuffer().Id == 0)
			cout << "glBlitFramebuffer called on Framebuffer 0." << endl;

		GetFramebufferLayer()->Blit(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
	}

	void glReadBuffer(GLenum mode)
	{
		GetFramebufferLayer()->GetReadFramebufferTarget().SetBuffers(mode);
	}

	void glDrawBuffer(GLenum mode)
	{
		GetFramebufferLayer()->GetDrawFramebufferTarget().SetBuffers(mode);
	}

	void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *data)
	{
		GetFramebufferLayer()->GetReadFramebufferTarget().ReadPixels(x, y, width, height, format, type, data);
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
DEFINE_PROCEDURE(glReadPixels);
