#include "DebugLayer.hpp"

#include "Originals/gl_core.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

bool DebugLayer::GetIsDebugOutputEnabled()
{
	return Originals::gl_core::IsEnabled(GL_DEBUG_OUTPUT);
}

void DebugLayer::SetIsDebugOutputEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_DEBUG_OUTPUT);
	else
		Originals::gl_core::Disable(GL_DEBUG_OUTPUT);
}

void DebugLayer::SetControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, bool enabled)
{
	Originals::gl_core::DebugMessageControl(source, type, severity, count, ids, enabled ? GL_TRUE : GL_FALSE);
}

void DebugLayer::SetCallback(GLDEBUGPROC callback, const void *userParam)
{
	Originals::gl_core::DebugMessageCallback(callback, userParam);
}
