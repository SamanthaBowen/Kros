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

inline static QueryLayer *GetQueryLayer()
{
	return Context::GetCurrent()->GetQueryLayer();
}

inline static auto GetQuery(GLuint id)
{
	return GetQueryLayer()->GetQuery(id);
}

inline static auto GetQueryTarget(GLenum name)
{
	return GetQueryLayer()->GetQueryTarget(name);
}

inline static auto GetBufferObject(GLuint id)
{
	return Context::GetCurrent()->GetBufferObjectLayer()->GetBufferObject(id);
}

extern "C"
{
	void glDeleteQueries(GLsizei n, const GLuint *ids)
	{
		GetQueryLayer()->Delete(array_view(ids, n));
	}

	void glGenQueries(GLsizei n, GLuint *ids)
	{
		GetQueryLayer()->Create(n, as_array(ids));
	}

	void glGetQueryBufferObjectiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferInt(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjectuiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferUint(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjecti64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferInt64(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjectui64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferUint64(GetBufferObject(buffer), pname, offset);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteQueries);
DEFINE_PROCEDURE(glGenQueries);
DEFINE_PROCEDURE(glGetQueryBufferObjectiv);
DEFINE_PROCEDURE(glGetQueryBufferObjectuiv);
DEFINE_PROCEDURE(glGetQueryBufferObjecti64v);
DEFINE_PROCEDURE(glGetQueryBufferObjectui64v);
