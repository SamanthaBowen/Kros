#include "SyncObject.hpp"

#include "Originals/gl_core/Synchronization.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void SyncObject::GetParameter(GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)
{
	Originals::gl_core::GetSynciv(Pointer, pname, bufSize, length, values);
}

GLenum SyncObject::ClientWait(GLbitfield flags, GLuint64 timeoutNs)
{
	return Originals::gl_core::ClientWaitSync(Pointer, flags, timeoutNs);
}

void SyncObject::Wait(GLbitfield flags, GLuint64 timeoutNs)
{
	Originals::gl_core::WaitSync(Pointer, flags, timeoutNs);
}
