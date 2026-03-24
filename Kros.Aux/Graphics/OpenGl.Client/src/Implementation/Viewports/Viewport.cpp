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

#include "Viewport.hpp"

#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Viewport.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void Viewport::SetDimensions(GLfloat x, GLfloat y, GLfloat w, GLfloat h)
{
	Originals::gl_core::ViewportIndexedf(Id, x, y, w, h);
}

void Viewport::SetDimensions(const GLfloat (&dimensions)[4])
{
	Originals::gl_core::ViewportIndexedfv(Id, &dimensions[0]);
}

void Viewport::SetDepthRange(GLdouble nearVal, GLdouble farVal)
{
	Originals::gl_core::DepthRangeIndexed(Id, nearVal, farVal);
}

bool Viewport::GetIsScissorTestEnabled()
{
	return Originals::gl_core::IsEnabledi(GL_SCISSOR_TEST, Id);
}

void Viewport::SetIsScissorTestEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enablei(GL_SCISSOR_TEST, Id);
	else
		Originals::gl_core::Disablei(GL_SCISSOR_TEST, Id);
}

void Viewport::SetScissor(GLint left, GLint bottom, GLsizei width, GLsizei height)
{
	Originals::gl_core::ScissorIndexed(Id, left, bottom, width, height);
}

void Viewport::SetScissor(const GLint (&scissor)[4])
{
	Originals::gl_core::ScissorIndexedv(Id, &scissor[0]);
}
