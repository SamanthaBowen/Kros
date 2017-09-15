#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLsync glFenceSync(GLenum condition, GLbitfield flags)
	{
		return Originals::gl_core::FenceSync(condition, flags);
	}

	void glDeleteSync(GLsync sync)
	{
		Originals::gl_core::DeleteSync(sync);
	}

	void glGetSynciv(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)
	{
		Originals::gl_core::GetSynciv(sync, pname, bufSize, length, values);
	}

	void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
	{
		Originals::gl_core::WaitSync(sync, flags, timeout);
	}

	GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
	{
		return Originals::gl_core::ClientWaitSync(sync, flags, timeout);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glFenceSync);
DEFINE_PROCEDURE(glDeleteSync);
DEFINE_PROCEDURE(glGetSynciv);
DEFINE_PROCEDURE(glWaitSync);
DEFINE_PROCEDURE(glClientWaitSync);
