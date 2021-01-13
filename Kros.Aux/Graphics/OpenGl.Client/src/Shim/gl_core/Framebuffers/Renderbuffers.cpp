#include <Unicorn/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Plusplus;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline FramebufferLayer *GetFramebufferLayer()
{
	return Context::GetCurrent()->GetFramebufferLayer();
}

static inline RenderbufferLayer *GetRenderbufferLayer()
{
	return Context::GetCurrent()->GetRenderbufferLayer();
}

static inline Renderbuffer GetRenderbuffer(GLuint id)
{
	return GetRenderbufferLayer()->GetRenderbuffer(id);
}

static inline RenderbufferTarget GetRenderbufferTarget(GLenum name)
{
	return GetRenderbufferLayer()->GetRenderbufferTarget(name);
}

extern "C"
{
	void glGenRenderbuffers(GLsizei n, GLuint *renderbuffers)
	{
		GetRenderbufferLayer()->CreateRenderbuffers(n, as_array(renderbuffers));
	}

	void glDeleteRenderbuffers(GLsizei n, const GLuint *renderbuffers)
	{
		GetRenderbufferLayer()->DeleteRenderbuffers(array_view(renderbuffers, n));
	}

	void glBindRenderbuffer(GLenum target, GLuint renderbuffer)
	{
		GetRenderbufferTarget(target).SetCurrent(GetRenderbuffer(renderbuffer));
	}

	void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
	{
		GetFramebufferLayer()->GetFramebufferTarget(target)
			.AttachRenderbuffer
			(
				attachment,
				GetRenderbufferTarget(renderbuffertarget),
				GetRenderbuffer(renderbuffer)
			);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenRenderbuffers);
DEFINE_PROCEDURE(glDeleteRenderbuffers);
DEFINE_PROCEDURE(glBindRenderbuffer);
DEFINE_PROCEDURE(glFramebufferRenderbuffer);
