#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core/BufferObject.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
using constarrayptr = const T(*)[];

template <typename T>
using arrayptr = T(*)[];

template <typename T>
inline static constarrayptr<T> ArrayCast(const T *values)
{
	return reinterpret_cast<constarrayptr<T>>(values);
}

template <typename T>
inline static arrayptr<T> ArrayCast(T *values)
{
	return reinterpret_cast<arrayptr<T>>(values);
}

inline static BufferObjectTargetRef GetBufferObjectTarget(GLenum id)
{
	return Context::CurrentContext->GetBufferObjectLayer()->GetBufferObjectTarget(id);
}

inline static BufferObjectRef GetBufferObject(GLuint id)
{
	return Context::CurrentContext->GetBufferObjectLayer()->GetBufferObject(id);
}

extern "C"
{
	void glGenBuffers(GLsizei n, GLuint *buffers)
	{
		Context::CurrentContext->GetBufferObjectLayer()->Create(n, *ArrayCast(buffers));
	}

	void glDeleteBuffers(GLsizei n, const GLuint *buffers)
	{
		Context::CurrentContext->GetBufferObjectLayer()->Delete(*ArrayCast(buffers), n);
	}

	void glBindBuffer(GLenum target, GLuint buffer)
	{
		GetBufferObjectTarget(target).Bind(GetBufferObject(buffer));
	}

	void glBindBufferBase(GLenum target, GLuint index, GLuint buffer)
	{
		GetBufferObjectTarget(target).BindBase(index, GetBufferObject(buffer));
	}

	void glBufferData(GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage)
	{
		GetBufferObjectTarget(target).Data(size, data, usage);
	}

	void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data)
	{
		GetBufferObjectTarget(target).Subdata(offset, size, data);
	}

	void *glMapBuffer(GLenum target, GLenum access)
	{
		return GetBufferObjectTarget(target).Map(access);
	}

	GLboolean glUnmapBuffer(GLenum target)
	{
		return GetBufferObjectTarget(target).Unmap();
	}

	void *glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)
	{
		return GetBufferObjectTarget(target).MapRange(offset, length, access);
	}

	void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length)
	{
		return GetBufferObjectTarget(target).FlushMappedRange(offset, length);
	}

	void glGetBufferPointerv(GLenum target, GLenum pname, GLvoid **params)
	{
		GetBufferObjectTarget(target).GetPointer(pname, *ArrayCast(params));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenBuffers);
DEFINE_PROCEDURE(glDeleteBuffers);
DEFINE_PROCEDURE(glBindBuffer);
DEFINE_PROCEDURE(glBindBufferBase);
DEFINE_PROCEDURE(glBufferData);
DEFINE_PROCEDURE(glBufferSubData);
DEFINE_PROCEDURE(glMapBuffer);
DEFINE_PROCEDURE(glUnmapBuffer);
DEFINE_PROCEDURE(glMapBufferRange);
DEFINE_PROCEDURE(glFlushMappedBufferRange);
DEFINE_PROCEDURE(glGetBufferPointerv);
