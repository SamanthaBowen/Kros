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

#include "SyncObject.hpp"

#include "Originals/gl_core/Synchronization.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void SyncObject::GetParameter(GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values)
{
	Originals::gl_core::GetSynciv(Pointer, pname, bufSize, length, values);
}

GLenum SyncObject::ClientWait(GLbitfield flags, GLuint64 timeoutNs)
{
	return Originals::gl_core::ClientWaitSync(Pointer, flags, timeoutNs);
}

void SyncObject::Wait(GLbitfield flags, GLuint64 timeoutNs)
{
	Originals::gl_core::WaitSync(Pointer, flags, timeoutNs);
}
