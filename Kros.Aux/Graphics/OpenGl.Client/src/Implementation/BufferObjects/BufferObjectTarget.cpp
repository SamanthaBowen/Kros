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

#include <Implementation/BufferObjects/BufferObjectTarget.hpp>
#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

BufferObject BufferObjectTarget::GetCurrent()
{
	GLuint bufferObjectId;

	OriginalGet(mBindingName, &bufferObjectId);
	return BufferObject(bufferObjectId);
}

GLint64 BufferObjectTarget::GetRangeSize()
{
	GLint64 rangeSize;

	OriginalGet(mRangeSizeName, &rangeSize);
	return rangeSize;
}

GLint BufferObjectTarget::GetMaxBindings()
{
	GLint maxBindings;

	OriginalGet(mMaxBindingsName, &maxBindings);
	return maxBindings;
}

void BufferObjectTarget::Bind(BufferObject bufferObject)
{
	Originals::gl_core::BindBuffer(GLenum(Name), bufferObject.Id);
}

void BufferObjectTarget::BindBase(GLuint index, BufferObject bufferObject)
{
	Originals::gl_core::BindBufferBase(GLenum(Name), index, bufferObject.Id);
}

void BufferObjectTarget::BindRange(GLuint index, BufferObject bufferObject, GLintptr offset, GLsizeiptr size)
{
	Originals::gl_core::BindBufferRange(GLenum(Name), index, bufferObject.Id, offset, size);
}

void BufferObjectTarget::SetStorage(GLsizeiptr size, const void *data, GLbitfield flags)
{
	Originals::gl_core::BufferStorage(GLenum(Name), size, data, flags);
}

void BufferObjectTarget::GetPointer(GLenum pname, GLvoid *(&params)[])
{
	Originals::gl_core::GetBufferPointerv(GLenum(Name), pname, &(params[0]));
}

void BufferObjectTarget::Data(GLsizeiptr size, const GLvoid *data, GLenum usage)
{
	Originals::gl_core::BufferData(GLenum(Name), size, data, usage);
}

void BufferObjectTarget::Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	Originals::gl_core::BufferSubData(GLenum(Name), offset, size, data);
}

void BufferObjectTarget::CopySubdata(BufferObjectTarget dest, GLintptr readOffset, GLintptr writeOffset, GLsizeiptr size)
{
	Originals::gl_core::CopyBufferSubData(GLenum(Name), GLenum(dest.Name), readOffset, writeOffset, size);
}

void *BufferObjectTarget::Map(GLenum access)
{
	return Originals::gl_core::MapBuffer(GLenum(Name), access);
}

void *BufferObjectTarget::MapRange(GLintptr offset, GLsizeiptr length, GLbitfield access)
{
	return Originals::gl_core::MapBufferRange(GLenum(Name), offset, length, access);
}

bool BufferObjectTarget::Unmap()
{
	return Originals::gl_core::UnmapBuffer(GLenum(Name));
}

void BufferObjectTarget::FlushMappedRange(GLintptr offset, GLsizeiptr length)
{
	Originals::gl_core::FlushMappedBufferRange(GLenum(Name), offset, length);
}
