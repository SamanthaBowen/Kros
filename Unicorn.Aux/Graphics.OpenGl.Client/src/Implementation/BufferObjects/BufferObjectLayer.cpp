#include "BufferObjectLayer.hpp"

#include "../Context.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void BufferObjectLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenBuffers(n, &(out[0]));
}

void BufferObjectLayer::Delete(const GLuint (&bufferObjects)[], GLsizei bufferObjectsSize)
{
	Originals::gl_core::DeleteBuffers(bufferObjectsSize, &(bufferObjects[0]));
}
