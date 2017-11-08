#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
inline static auto &ArrayCast(const T *values)
{
	return *reinterpret_cast<const T(*)[]>(values);
}

template <typename T>
inline static auto &ArrayCast(T *values)
{
	return *reinterpret_cast<T(*)[]>(values);
}

static inline VertexArrayLayer *GetVertexArrayLayer()
{
	return Context::GetCurrent()->GetVertexArrayLayer();
}

inline static VertexArrayTargetRef GetVertexArrayTarget()
{
	return GetVertexArrayLayer()->GetVertexArrayTarget();
}

inline static VertexArrayRef GetVertexArray(GLuint id)
{
	return GetVertexArrayLayer()->GetVertexArray(id);
}

extern "C"
{
	void glGenVertexArrays(GLsizei n, GLuint *arrays)
	{
		GetVertexArrayLayer()->Create(n, ArrayCast(arrays));
	}

	void glDeleteVertexArrays(GLsizei n, const GLuint *arrays)
	{
		GetVertexArrayLayer()->Delete(ArrayCast(arrays), n);
	}

	void glBindVertexArray(GLuint array)
	{
		GetVertexArrayTarget().Bind(GetVertexArray(array));
	}

	void glEnableVertexAttribArray(GLuint index)
	{
		GetVertexArrayTarget().EnableAttributeArray(index);
	}

	void glDisableVertexAttribArray(GLuint index)
	{
		GetVertexArrayTarget().DisableAttributeArray(index);
	}

	// TODO: Move to Vertex Array or something.

	void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid *pointer)
	{
		Originals::gl_core::VertexAttribPointer(index, size, type, normalized, stride, pointer);
	}

	void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		Originals::gl_core::VertexAttribIPointer(index, size, type, stride, pointer);
	}

	void glVertexAttribLPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		Originals::gl_core::VertexAttribLPointer(index, size, type, stride, pointer);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenVertexArrays);
DEFINE_PROCEDURE(glDeleteVertexArrays);
DEFINE_PROCEDURE(glBindVertexArray);
DEFINE_PROCEDURE(glEnableVertexAttribArray);
DEFINE_PROCEDURE(glDisableVertexAttribArray);
DEFINE_PROCEDURE(glVertexAttribPointer);
DEFINE_PROCEDURE(glVertexAttribIPointer);
DEFINE_PROCEDURE(glVertexAttribLPointer);
