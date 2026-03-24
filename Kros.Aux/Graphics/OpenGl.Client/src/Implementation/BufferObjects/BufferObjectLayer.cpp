/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "BufferObjectLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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
