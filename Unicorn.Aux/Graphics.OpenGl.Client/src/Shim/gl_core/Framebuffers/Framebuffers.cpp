#include <iostream>
#include <Unicorn/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Plusplus;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline FramebufferLayer *GetFramebufferLayer()
{
	return GetContext()->GetFramebufferLayer();
}

static inline Texture GetTexture(GLuint id)
{
	return GetContext()->GetTextureLayer()->GetTexture(id);
}

extern "C"
{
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

	void glGenFramebuffers(GLsizei n, GLuint *ids)
	{
		GetFramebufferLayer()->CreateFramebuffers(n, as_array(ids));
	}

	void glDeleteFramebuffers(GLsizei n, const GLuint *framebuffers)
	{
		GetFramebufferLayer()->DeleteFramebuffers(array_view(framebuffers, n));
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
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture(attachment, GetTexture(texture), level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture(attachment, GetTexture(texture), level);
				break;
		}
	}

	void glFramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture1D(attachment, textarget, GetTexture(texture), level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture1D(attachment, textarget, GetTexture(texture), level);
				break;
		}
	}

	void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture2D(attachment, textarget, GetTexture(texture), level);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture2D(attachment, textarget, GetTexture(texture), level);
				break;
		}
	}

	void glFramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint layer)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTexture3D(attachment, textarget, GetTexture(texture), level, layer);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTexture3D(attachment, textarget, GetTexture(texture), level, layer);
				break;
		}
	}

	void glFramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)
	{
		switch (target)
		{
			case GL_FRAMEBUFFER:
				GetFramebufferLayer()->GetDrawFramebufferTarget().AttachTextureLayer(attachment, GetTexture(texture), level, layer);
				break;
			default:
				GetFramebufferLayer()->GetFramebufferTarget(target).AttachTextureLayer(attachment, GetTexture(texture), level, layer);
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
		FramebufferTarget(GetFramebufferLayer()->GetDrawFramebufferTarget()).SetBuffers(mode);
	}

	void glDrawBuffers(GLsizei n, const GLenum *bufs)
	{
		GetFramebufferLayer()->GetDrawFramebufferTarget().SetBuffers(array_view(bufs, n));
	}

	void glReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, GLvoid *data)
	{
		GetFramebufferLayer()->GetReadFramebufferTarget().ReadPixels(x, y, width, height, format, type, data);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindFramebuffer);
DEFINE_PROCEDURE(glGenFramebuffers);
DEFINE_PROCEDURE(glDeleteFramebuffers);
DEFINE_PROCEDURE(glCheckFramebufferStatus);
DEFINE_PROCEDURE(glFramebufferTexture);
DEFINE_PROCEDURE(glFramebufferTexture1D);
DEFINE_PROCEDURE(glFramebufferTexture2D);
DEFINE_PROCEDURE(glFramebufferTexture3D);
DEFINE_PROCEDURE(glFramebufferTextureLayer);
DEFINE_PROCEDURE(glBlitFramebuffer);
DEFINE_PROCEDURE(glReadBuffer);
DEFINE_PROCEDURE(glDrawBuffer);
DEFINE_PROCEDURE(glDrawBuffers);
DEFINE_PROCEDURE(glReadPixels);
