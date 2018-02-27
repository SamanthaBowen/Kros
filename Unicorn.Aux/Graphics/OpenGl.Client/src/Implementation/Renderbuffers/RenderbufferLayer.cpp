#include "RenderbufferLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

RenderbufferLayer::RenderbufferLayer(Context *context) :
	mContext(context),
	mCurrentRenderbuffer(0)
{
}

void RenderbufferLayer::CreateRenderbuffers(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenRenderbuffers(n, &out[0]);
}

void RenderbufferLayer::DeleteRenderbuffers(Utils::array_view<GLuint> renderbuffers)
{
	Originals::gl_core::DeleteRenderbuffers(renderbuffers.size(), renderbuffers.data());
}

RenderbufferTarget RenderbufferLayer::GetRenderbufferTarget(GLenum name)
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
