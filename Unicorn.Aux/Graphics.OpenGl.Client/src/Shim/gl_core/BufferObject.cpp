#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core/BufferObject.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenBuffers(GLsizei n, GLuint *buffers)
	{
		Originals::gl_core::GenBuffers(n, buffers);
	}

	void glDeleteBuffers(GLsizei n, const GLuint *buffers)
	{
		Originals::gl_core::DeleteBuffers(n, buffers);
	}

	void glBindBuffer(GLenum target, GLuint buffer)
	{
		Originals::gl_core::BindBuffer(target, buffer);
	}

	void glBindBufferBase(GLenum target, GLuint index, GLuint buffer)
	{
		Originals::gl_core::BindBufferBase(target, index, buffer);
	}

	void glBufferData(GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage)
	{
		Originals::gl_core::BufferData(target, size, data, usage);
	}

	void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data)
	{
		Originals::gl_core::BufferSubData(target, offset, size, data);
	}

	void *glMapBuffer(GLenum target, GLenum access)
	{
		return Originals::gl_core::MapBuffer(target, access);
	}

	GLboolean glUnmapBuffer(GLenum target)
	{
		return Originals::gl_core::UnmapBuffer(target);
	}

	void *glMapBufferRange(GLenum target, GLintptr offset, GLsizeiptr length, GLbitfield access)
	{
		return Originals::gl_core::MapBufferRange(target, offset, length, access);
	}

	void glFlushMappedBufferRange(GLenum target, GLintptr offset, GLsizeiptr length)
	{
		Originals::gl_core::FlushMappedBufferRange(target, offset, length);
	}

	void glGetBufferPointerv(GLenum target, GLenum pname, GLvoid **params)
	{
		Originals::gl_core::GetBufferPointerv(target, pname, params);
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
