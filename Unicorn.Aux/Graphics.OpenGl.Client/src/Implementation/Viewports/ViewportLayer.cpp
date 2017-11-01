#include "ViewportLayer.hpp"

#include "Originals/gl_core/Viewport.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ViewportLayer::SetClipControl(GLenum origin, GLenum depth)
{
	Originals::gl_core::ClipControl(origin, depth);
}
