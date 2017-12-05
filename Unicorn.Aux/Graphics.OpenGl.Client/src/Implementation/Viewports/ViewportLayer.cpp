#include "ViewportLayer.hpp"

#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Viewport.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ViewportLayer::SetClipControl(GLenum origin, GLenum depth)
{
	Originals::gl_core::ClipControl(origin, depth);
}

bool ViewportLayer::GetIsScissorTestEnabled()
{
	return Originals::gl_core::IsEnabled(GL_SCISSOR_TEST);
}

void ViewportLayer::SetIsScissorTestEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_SCISSOR_TEST);
	else
		Originals::gl_core::Disable(GL_SCISSOR_TEST);
}
