#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline SyncLayer *GetSyncLayer()
{
	return Context::GetCurrent()->GetSyncLayer();
}

static inline SyncObject GetSyncObject(GLsync sync)
{
	return GetSyncLayer()->GetSync(sync);
}

extern "C"
{
	GLenum glClientWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
	{
		return GetSyncObject(sync).ClientWait(flags, timeout);
	}

	void glFinish()
	{
		GetSyncLayer()->Finish();
	}

	void glFlush()
	{
		GetSyncLayer()->Flush();
	}

	GLsync glFenceSync(GLenum condition, GLbitfield flags)
	{
		return GetSyncLayer()->CreateFenceSync(condition, flags).Pointer;
	}

	void glDeleteSync(GLsync sync)
	{
		GetSyncLayer()->DeleteSync(GetSyncObject(sync));
	}

	void glGetSynciv(GLsync sync, GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)
	{
		GetSyncObject(sync).GetParameter(pname, bufSize, length, values);
	}

	void glWaitSync(GLsync sync, GLbitfield flags, GLuint64 timeout)
	{
		GetSyncObject(sync).Wait(flags, timeout);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glClientWaitSync);
DEFINE_PROCEDURE(glFinish);
DEFINE_PROCEDURE(glFlush);
DEFINE_PROCEDURE(glFenceSync);
DEFINE_PROCEDURE(glDeleteSync);
DEFINE_PROCEDURE(glGetSynciv);
DEFINE_PROCEDURE(glWaitSync);
