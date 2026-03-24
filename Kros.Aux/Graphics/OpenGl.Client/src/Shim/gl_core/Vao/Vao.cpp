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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline VertexArrayLayer *GetVertexArrayLayer()
{
	return GetContext()->GetVertexArrayLayer();
}

inline static auto GetVertexArrayTarget()
{
	return GetVertexArrayLayer()->GetVertexArrayTarget();
}

inline static auto GetVertexArray(GLuint id)
{
	return GetVertexArrayLayer()->GetVertexArray(id);
}

static inline auto GetBufferObject(GLuint id)
{
	return GetContext()->GetBufferObjectLayer()->GetBufferObject(id);
}

extern "C"
{
	void glBindVertexArray(GLuint array)
	{
		GetVertexArrayTarget().Bind(GetVertexArray(array));
	}

	void glBindVertexBuffer(GLuint bindingindex, GLuint buffer, GLintptr offset, GLsizei stride)
	{
		GetVertexArrayTarget().BindVertexBuffer(bindingindex, GetBufferObject(buffer), offset, stride);
	}

	void glGenVertexArrays(GLsizei n, GLuint *arrays)
	{
		GetVertexArrayLayer()->Create(n, as_array(arrays));
	}

	void glDeleteVertexArrays(GLsizei n, const GLuint *arrays)
	{
		GetVertexArrayLayer()->Delete(array_view(arrays, n));
	}

	void glEnableVertexAttribArray(GLuint index)
	{
		GetVertexArrayTarget().EnableAttributeArray(index);
	}

	void glDisableVertexAttribArray(GLuint index)
	{
		GetVertexArrayTarget().DisableAttributeArray(index);
	}

	void glVertexAttribFormat(GLuint attribindex, GLint size, GLenum type, GLboolean normalized, GLuint relativeoffset)
	{
		GetVertexArrayTarget().SetAttributeFormatF(attribindex, size, type, normalized, relativeoffset);
	}

	void glVertexAttribIFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset)
	{
		GetVertexArrayTarget().SetAttributeFormatI(attribindex, size, type, relativeoffset);
	}

	void glVertexAttribLFormat(GLuint attribindex, GLint size, GLenum type, GLuint relativeoffset)
	{
		GetVertexArrayTarget().SetAttributeFormatL(attribindex, size, type, relativeoffset);
	}

	void glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid *pointer)
	{
		GetVertexArrayTarget().SetAttributePointerF(index, size, type, normalized, stride, ptrdiff_t(pointer));
	}

	void glVertexAttribIPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		GetVertexArrayTarget().SetAttributePointerI(index, size, type, stride, ptrdiff_t(pointer));
	}

	void glVertexAttribLPointer(GLuint index, GLint size, GLenum type, GLsizei stride, const GLvoid *pointer)
	{
		GetVertexArrayTarget().SetAttributePointerL(index, size, type, stride, ptrdiff_t(pointer));
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindVertexArray);
DEFINE_PROCEDURE(glBindVertexBuffer);
DEFINE_PROCEDURE(glGenVertexArrays);
DEFINE_PROCEDURE(glDeleteVertexArrays);
DEFINE_PROCEDURE(glEnableVertexAttribArray);
DEFINE_PROCEDURE(glDisableVertexAttribArray);
DEFINE_PROCEDURE(glVertexAttribFormat);
DEFINE_PROCEDURE(glVertexAttribIFormat);
DEFINE_PROCEDURE(glVertexAttribLFormat);
DEFINE_PROCEDURE(glVertexAttribPointer);
DEFINE_PROCEDURE(glVertexAttribIPointer);
DEFINE_PROCEDURE(glVertexAttribLPointer);
