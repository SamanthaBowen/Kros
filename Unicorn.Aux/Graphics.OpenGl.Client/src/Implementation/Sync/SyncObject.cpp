#include "SyncLayer.hpp"

#include "Originals/gl_core/Synchronization.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void SyncObject::GetParameter(GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)
{
	Originals::gl_core::GetSynciv(Name, pname, bufSize, length, values);
}

GLenum SyncObject::ClientWait(GLbitfield flags, GLuint64 timeoutNs)
{
	return Originals::gl_core::ClientWaitSync(Name, flags, timeoutNs);
}

void SyncObject::Wait(GLbitfield flags, GLuint64 timeoutNs)
{
	Originals::gl_core::WaitSync(Name, flags, timeoutNs);
}
