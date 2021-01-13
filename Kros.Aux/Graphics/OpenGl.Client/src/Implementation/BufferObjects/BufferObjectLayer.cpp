#include "BufferObjectLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

GLint BufferObjectLayer::GetMaxAtomicCounterBufferSize()
{
	GLint maxAtomicCounterBufferSize;

	OriginalGet(GL_MAX_ATOMIC_COUNTER_BUFFER_SIZE, &maxAtomicCounterBufferSize);
	return maxAtomicCounterBufferSize;
}

GLint BufferObjectLayer::GetMaxTextureBufferTexelCount()
{
	GLint maxTextureBufferTexelCount;

	OriginalGet(GL_MAX_TEXTURE_BUFFER_SIZE, &maxTextureBufferTexelCount);
	return maxTextureBufferTexelCount;
}

void BufferObjectLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenBuffers(n, &(out[0]));
}

void BufferObjectLayer::Delete(const array_view<GLuint> &bufferObjects)
{
	Originals::gl_core::DeleteBuffers(bufferObjects.size(), bufferObjects.data());
}
