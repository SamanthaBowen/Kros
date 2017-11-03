#include "BufferObjectTargetRef.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

BufferObjectRef BufferObjectTargetRef::GetCurrent()
{
	GLuint bufferObjectId;

	OriginalGet(mBindingName, &bufferObjectId);
	return BufferObjectRef(bufferObjectId);
}

void BufferObjectTargetRef::Bind(BufferObjectRef bufferObject)
{
	Originals::gl_core::BindBuffer(Name, bufferObject.Id);
}

void BufferObjectTargetRef::BindBase(GLuint index, BufferObjectRef bufferObject)
{
	Originals::gl_core::BindBufferBase(Name, index, bufferObject.Id);
}

void BufferObjectTargetRef::BindRange(GLuint index, BufferObjectRef bufferObject, GLintptr offset, GLsizeiptr size)
{
	Originals::gl_core::BindBufferRange(Name, index, bufferObject.Id, offset, size);
}

void BufferObjectTargetRef::SetStorage(GLsizeiptr size, const void *data, GLbitfield flags)
{
	Originals::gl_core::BufferStorage(Name, size, data, flags);
}

void BufferObjectTargetRef::GetPointer(GLenum pname, GLvoid *(&params)[])
{
	Originals::gl_core::GetBufferPointerv(Name, pname, &(params[0]));
}

void BufferObjectTargetRef::Data(GLsizeiptr size, const GLvoid *data, GLenum usage)
{
	Originals::gl_core::BufferData(Name, size, data, usage);
}

void BufferObjectTargetRef::Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	Originals::gl_core::BufferSubData(Name, offset, size, data);
}

void *BufferObjectTargetRef::Map(GLenum access)
{
	return Originals::gl_core::MapBuffer(Name, access);
}

void *BufferObjectTargetRef::MapRange(GLintptr offset, GLsizeiptr length, GLbitfield access)
{
	return Originals::gl_core::MapBufferRange(Name, offset, length, access);
}

bool BufferObjectTargetRef::Unmap()
{
	return Originals::gl_core::UnmapBuffer(Name);
}

void BufferObjectTargetRef::FlushMappedRange(GLintptr offset, GLsizeiptr length)
{
	Originals::gl_core::FlushMappedBufferRange(Name, offset, length);
}
