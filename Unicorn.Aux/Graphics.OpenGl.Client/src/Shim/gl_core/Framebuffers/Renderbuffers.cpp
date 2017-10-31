#include <iostream>

#include "Originals/gl_core/Framebuffer.hpp"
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

extern "C"
{
	// TODO: Renderbuffer Implementation

	void glGenRenderbuffers(GLsizei n, GLuint *renderbuffers)
	{
		Originals::gl_core::GenRenderbuffers(n, renderbuffers);
	}

	void glDeleteRenderbuffers(GLsizei n, const GLuint *renderbuffers)
	{
		Originals::gl_core::DeleteRenderbuffers(n, renderbuffers);
	}

	void glBindRenderbuffer(GLenum target, GLuint renderbuffer)
	{
		Originals::gl_core::BindRenderbuffer(target, renderbuffer);
	}

	void glFramebufferRenderbuffer(GLenum target, GLenum attachment, GLenum renderbuffertarget, GLuint renderbuffer)
	{
		Originals::gl_core::FramebufferRenderbuffer(target, attachment, renderbuffertarget, renderbuffer);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenRenderbuffers);
DEFINE_PROCEDURE(glDeleteRenderbuffers);
DEFINE_PROCEDURE(glBindRenderbuffer);
DEFINE_PROCEDURE(glFramebufferRenderbuffer);
