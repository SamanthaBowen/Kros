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

static inline BufferObjectLayer *GetBufferObjectLayer()
{
	return Context::GetCurrent()->GetBufferObjectLayer();
}

inline static auto GetBufferObjectTarget(GLenum id)
{
	return GetBufferObjectLayer()->GetBufferObjectTarget(BufferObjectTargetName(id));
}

inline static auto GetBufferObject(GLuint id)
{
	return GetBufferObjectLayer()->GetBufferObject(id);
}

extern "C"
{
	void glBindBuffer(GLenum target, GLuint buffer)
	{
		GetBufferObjectTarget(target).Bind(GetBufferObject(buffer));
	}

	void glBindBufferBase(GLenum target, GLuint index, GLuint buffer)
	{
		GetBufferObjectTarget(target).BindBase(index, GetBufferObject(buffer));
	}

	void glBindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)
	{
		GetBufferObjectTarget(target).BindRange(index, GetBufferObject(buffer), offset, size);
	}

	void glBufferData(GLenum target, GLsizeiptr size, const GLvoid *data, GLenum usage)
	{
		GetBufferObjectTarget(target).Data(size, data, usage);
	}

	void glBufferStorage(GLenum target, GLsizeiptr size, const void *data, GLbitfield flags)
	{
		GetBufferObjectTarget(target).SetStorage(size, data, flags);
	}

	void glBufferSubData(GLenum target, GLintptr offset, GLsizeiptr size, const GLvoid *data)
	{
		GetBufferObjectTarget(target).Subdata(offset, size, data);
	}

	void glCopyBufferSubData(GLenum readtarget, GLenum writetarget, GLintptr readoffset, GLintptr writeoffset, GLsizeiptr size)
	{
		GetBufferObjectTarget(readtarget).CopySubdata(GetBufferObjectTarget(writetarget), readoffset, writeoffset, size);
	}

	void glDeleteBuffers(GLsizei n, const GLuint *buffers)
	{
		GetBufferObjectLayer()->Delete(array_view(buffers, n));
	}

	void glGenBuffers(GLsizei n, GLuint *buffers)
	{
		GetBufferObjectLayer()->Create(n, as_array(buffers));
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
		GetBufferObjectTarget(target).GetPointer(pname, as_array(params));
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindBuffer);
DEFINE_PROCEDURE(glBindBufferBase);
DEFINE_PROCEDURE(glBindBufferRange);
DEFINE_PROCEDURE(glBufferData);
DEFINE_PROCEDURE(glBufferStorage);
DEFINE_PROCEDURE(glBufferSubData);
DEFINE_PROCEDURE(glCopyBufferSubData);
DEFINE_PROCEDURE(glDeleteBuffers);
DEFINE_PROCEDURE(glGenBuffers);
DEFINE_PROCEDURE(glMapBuffer);
DEFINE_PROCEDURE(glUnmapBuffer);
DEFINE_PROCEDURE(glMapBufferRange);
DEFINE_PROCEDURE(glFlushMappedBufferRange);
DEFINE_PROCEDURE(glGetBufferPointerv);
