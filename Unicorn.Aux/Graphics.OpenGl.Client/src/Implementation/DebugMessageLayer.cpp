#include "DebugMessageLayer.hpp"

#include "Originals/gl_core.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void DebugMessageLayer::SetControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, bool enabled)
{
	Originals::gl_core::DebugMessageControl(source, type, severity, count, ids, enabled ? GL_TRUE : GL_FALSE);
}

void DebugMessageLayer::SetCallback(GLDEBUGPROC callback, const void *userParam)
{
	Originals::gl_core::DebugMessageCallback(callback, userParam);
}
