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

#include "PointerObject.hpp"

#include "Originals/gl_core/Label.hpp"

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void PointerObject<const void *>::GetLabel(GLsizei bufSize, GLsizei *length, char *label)
{
	Originals::gl_core::GetObjectPtrLabel(Pointer, bufSize, length, label);
}

void PointerObject<const void *>::SetLabel(GLsizei length, const char *label)
{
	Originals::gl_core::ObjectPtrLabel(Pointer, length, label);
}
