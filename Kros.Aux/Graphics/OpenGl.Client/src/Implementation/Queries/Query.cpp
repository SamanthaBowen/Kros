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

#include "Query.hpp"

#include "Originals/gl_core/Query.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void Query::WriteParameterToBufferInt(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectiv(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferUint(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectuiv(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferInt64(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjecti64v(Id, buffer.Id, pname, offset);
}

void Query::WriteParameterToBufferUint64(BufferObject buffer, GLenum pname, GLintptr offset)
{
	Originals::gl_core::GetQueryBufferObjectui64v(Id, buffer.Id, pname, offset);
}
