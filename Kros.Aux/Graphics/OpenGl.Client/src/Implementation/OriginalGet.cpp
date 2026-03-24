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

#include "OriginalGet.hpp"

#include "Originals/gl_core/Get.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;

void detail::OriginalGet(GLenum pname, GLboolean *params)
{
	Originals::gl_core::GetBooleanv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLdouble *params)
{
	Originals::gl_core::GetDoublev(pname, params);
}

void detail::OriginalGet(GLenum pname, GLfloat *params)
{
	Originals::gl_core::GetFloatv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLint *params)
{
	Originals::gl_core::GetIntegerv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLuint *params)
{
	Originals::gl_core::GetIntegerv(pname, reinterpret_cast<GLint*>(params));
}

void detail::OriginalGet(GLenum pname, GLint64 *params)
{
	Originals::gl_core::GetInteger64v(pname, params);
}

void detail::OriginalGet(GLenum pname, GLvoid **params)
{
	Originals::gl_core::GetPointerv(pname, params);
}

void detail::OriginalGet(GLenum pname, const GLubyte **params)
{
	*params = Originals::gl_core::GetString(pname);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLboolean *params)
{
	Originals::gl_core::GetBooleani_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLdouble *params)
{
	Originals::gl_core::GetDoublei_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLfloat *params)
{
	Originals::gl_core::GetFloati_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLint *params)
{
	Originals::gl_core::GetIntegeri_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLint64 *params)
{
	Originals::gl_core::GetInteger64i_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, const GLubyte **params)
{
	*params = Originals::gl_core::GetStringi(pname, index);
}
