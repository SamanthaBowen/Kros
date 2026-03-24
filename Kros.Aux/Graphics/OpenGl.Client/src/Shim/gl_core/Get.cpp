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

#include <iostream>
#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	void glGetBooleanv(GLenum pname, GLboolean *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetDoublev(GLenum pname, GLdouble *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetFloatv(GLenum pname, GLfloat *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetIntegerv(GLenum pname, GLint *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetInteger64v(GLenum pname, GLint64 *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetPointerv(GLenum pname, GLvoid **params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	const GLubyte *glGetString(GLenum name)
	{
		const GLubyte *str;

		GetContext()->Get(name, str);
		return str;
	}

	void glGetBooleani_v(GLenum pname, GLuint index, GLboolean *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetDoublei_v(GLenum pname, GLuint index, GLdouble *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetFloati_v(GLenum pname, GLuint index, GLfloat *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetIntegeri_v(GLenum pname, GLuint index, GLint *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetInteger64i_v(GLenum pname, GLuint index, GLint64 *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	const GLubyte *glGetStringi(GLenum name, GLuint index)
	{
		const GLubyte *str;

		GetContext()->Get(name, index, str);
		return str;
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetBooleanv);
DEFINE_PROCEDURE(glGetDoublev);
DEFINE_PROCEDURE(glGetFloatv);
DEFINE_PROCEDURE(glGetIntegerv);
DEFINE_PROCEDURE(glGetInteger64v);
DEFINE_PROCEDURE(glGetPointerv);
DEFINE_PROCEDURE(glGetString);
DEFINE_PROCEDURE(glGetBooleani_v);
DEFINE_PROCEDURE(glGetDoublei_v);
DEFINE_PROCEDURE(glGetFloati_v);
DEFINE_PROCEDURE(glGetIntegeri_v);
DEFINE_PROCEDURE(glGetInteger64i_v);
DEFINE_PROCEDURE(glGetStringi);
