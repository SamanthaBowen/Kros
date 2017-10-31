#include "FramebufferLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

FramebufferLayer::FramebufferLayer(Context *context) :
	mContext(context),
	mCurrentDrawFramebuffer(0),
	mCurrentReadFramebuffer(0)
{
}

void FramebufferLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenFramebuffers(n, &out[0]);
}

void FramebufferLayer::Delete(array_view<GLuint> framebuffers)
{
	Originals::gl_core::DeleteFramebuffers(framebuffers.size(), framebuffers.data());
}

FramebufferTargetRef FramebufferLayer::GetFramebufferTarget(GLuint id)
{
	switch (id)
	{
		case GL_DRAW_FRAMEBUFFER:
			return GetDrawFramebufferTarget();
		case GL_READ_FRAMEBUFFER:
			return GetReadFramebufferTarget();
		case GL_FRAMEBUFFER:
			return GetDrawFramebufferTarget();
		default:
			mContext->PushError(GL_INVALID_ENUM);
			return FramebufferTargetRef(nullptr);
	}
}

void FramebufferLayer::SetCurrentFramebuffer(FramebufferRef framebuffer)
{
	Originals::gl_core::BindFramebuffer(GL_FRAMEBUFFER, framebuffer.Id);
	Context::OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);
	Context::OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);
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
