#include "FramebufferLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

FramebufferLayer::FramebufferLayer(Context *context) :
	mContext(context),
	mCurrentDrawFramebuffer(0),
	mCurrentReadFramebuffer(0),
	mCurrentRenderbuffer(0)
{
}

bool FramebufferLayer::GetIsSrgbEnabled()
{
	return Originals::gl_core::IsEnabled(GL_FRAMEBUFFER_SRGB);
}

void FramebufferLayer::SetIsSrgbEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_FRAMEBUFFER_SRGB);
	else
		Originals::gl_core::Disable(GL_FRAMEBUFFER_SRGB);
}

void FramebufferLayer::CreateFramebuffers(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenFramebuffers(n, &out[0]);
}

void FramebufferLayer::DeleteFramebuffers(array_view<GLuint> framebuffers)
{
	Originals::gl_core::DeleteFramebuffers(framebuffers.size(), framebuffers.data());
}

FramebufferTarget FramebufferLayer::GetFramebufferTarget(GLenum name)
{
	switch (name)
	{
		case GL_DRAW_FRAMEBUFFER:
			return GetDrawFramebufferTarget();
		case GL_READ_FRAMEBUFFER:
			return GetReadFramebufferTarget();
		case GL_FRAMEBUFFER:
			return GetDrawFramebufferTarget();
		default:
			mContext->PushError(GL_INVALID_ENUM);
			return FramebufferTarget(nullptr);
	}
}

void FramebufferLayer::SetCurrentFramebuffer(Framebuffer framebuffer)
{
	Originals::gl_core::BindFramebuffer(GL_FRAMEBUFFER, framebuffer.Id);
	OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);
	OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);
}

void FramebufferLayer::CreateRenderbuffers(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenRenderbuffers(n, &out[0]);
}

void FramebufferLayer::DeleteRenderbuffers(Utils::array_view<GLuint> renderbuffers)
{
	Originals::gl_core::DeleteRenderbuffers(renderbuffers.size(), renderbuffers.data());
}

RenderbufferTarget FramebufferLayer::GetRenderbufferTarget(GLenum name)
{
	switch (name)
	{
		case GL_RENDERBUFFER:
			return GetRenderbufferTarget();
		default:
			mContext->PushError(GL_INVALID_ENUM);
			return RenderbufferTarget(nullptr);
	}
}

void FramebufferLayer::Blit
(
	GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1,
	GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1,
	GLbitfield mask, GLenum filter
)
{
	Originals::gl_core::BlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);
}
