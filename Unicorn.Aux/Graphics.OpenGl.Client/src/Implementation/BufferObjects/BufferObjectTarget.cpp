#include <Implementation/BufferObjects/BufferObjectTarget.hpp>
#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

BufferObject BufferObjectTarget::GetCurrent()
{
	GLuint bufferObjectId;

	OriginalGet(mBindingName, &bufferObjectId);
	return BufferObject(bufferObjectId);
}

void BufferObjectTarget::Bind(BufferObject bufferObject)
{
	Originals::gl_core::BindBuffer(Name, bufferObject.Id);
}

void BufferObjectTarget::BindBase(GLuint index, BufferObject bufferObject)
{
	Originals::gl_core::BindBufferBase(Name, index, bufferObject.Id);
}

void BufferObjectTarget::BindRange(GLuint index, BufferObject bufferObject, GLintptr offset, GLsizeiptr size)
{
	Originals::gl_core::BindBufferRange(Name, index, bufferObject.Id, offset, size);
}

void BufferObjectTarget::SetStorage(GLsizeiptr size, const void *data, GLbitfield flags)
{
	Originals::gl_core::BufferStorage(Name, size, data, flags);
}

void BufferObjectTarget::GetPointer(GLenum pname, GLvoid *(&params)[])
{
	Originals::gl_core::GetBufferPointerv(Name, pname, &(params[0]));
}

void BufferObjectTarget::Data(GLsizeiptr size, const GLvoid *data, GLenum usage)
{
	Originals::gl_core::BufferData(Name, size, data, usage);
}

void BufferObjectTarget::Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	Originals::gl_core::BufferSubData(Name, offset, size, data);
}

void *BufferObjectTarget::Map(GLenum access)
{
	return Originals::gl_core::MapBuffer(Name, access);
}

void *BufferObjectTarget::MapRange(GLintptr offset, GLsizeiptr length, GLbitfield access)
{
	return Originals::gl_core::MapBufferRange(Name, offset, length, access);
}

bool BufferObjectTarget::Unmap()
{
	return Originals::gl_core::UnmapBuffer(Name);
}

void BufferObjectTarget::FlushMappedRange(GLintptr offset, GLsizeiptr length)
{
	Originals::gl_core::FlushMappedBufferRange(Name, offset, length);
}
