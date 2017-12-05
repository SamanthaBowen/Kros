#include "BufferObjectLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void BufferObjectLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenBuffers(n, &(out[0]));
}

void BufferObjectLayer::Delete(const array_view<GLuint> &bufferObjects)
{
	Originals::gl_core::DeleteBuffers(bufferObjects.size(), bufferObjects.data());
}
