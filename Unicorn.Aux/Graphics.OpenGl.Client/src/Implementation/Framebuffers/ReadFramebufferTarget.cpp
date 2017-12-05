#include "ReadFramebufferTarget.hpp"

#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ReadFramebufferTarget::ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *data)
{
	Originals::gl_core::ReadPixels(x, y, width, height, format, type, data);
}
