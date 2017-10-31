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
	Originals::gl_core::BindBuffer(Id, bufferObject.Id);
}

void BufferObjectTargetRef::BindBase(GLuint index, BufferObjectRef bufferObject)
{
	Originals::gl_core::BindBufferBase(Id, index, bufferObject.Id);
}

void BufferObjectTargetRef::GetPointer(GLenum pname, GLvoid *(&params)[])
{
	Originals::gl_core::GetBufferPointerv(Id, pname, &(params[0]));
}

void BufferObjectTargetRef::Data(GLsizeiptr size, const GLvoid *data, GLenum usage)
{
	Originals::gl_core::BufferData(Id, size, data, usage);
}

void BufferObjectTargetRef::Subdata(GLintptr offset, GLsizeiptr size, const GLvoid *data)
{
	Originals::gl_core::BufferSubData(Id, offset, size, data);
}

void *BufferObjectTargetRef::Map(GLenum access)
{
	return Originals::gl_core::MapBuffer(Id, access);
}

void *BufferObjectTargetRef::MapRange(GLintptr offset, GLsizeiptr length, GLbitfield access)
{
	return Originals::gl_core::MapBufferRange(Id, offset, length, access);
}

bool BufferObjectTargetRef::Unmap()
{
	return Originals::gl_core::UnmapBuffer(Id);
}

void BufferObjectTargetRef::FlushMappedRange(GLintptr offset, GLsizeiptr length)
{
	Originals::gl_core::FlushMappedBufferRange(Id, offset, length);
}
