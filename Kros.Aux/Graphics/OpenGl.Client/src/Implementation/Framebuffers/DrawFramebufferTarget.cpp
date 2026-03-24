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

#include "DrawFramebufferTarget.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

GLint DrawFramebufferTarget::GetMaxBufferCount()
{
	GLint maxBufferCount;

	OriginalGet(GL_MAX_DRAW_BUFFERS, &maxBufferCount);
	return maxBufferCount;
}

void DrawFramebufferTarget::SetBuffers(const array_view<GLenum> &buffers)
{
	Originals::gl_core::DrawBuffers(buffers.size(), buffers.data());
}

void DrawFramebufferTarget::Clear(GLbitfield mask)
{
	Originals::gl_core::Clear(mask);
}

void DrawFramebufferTarget::SetClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
	Originals::gl_core::ClearColor(red, green, blue, alpha);
}

void DrawFramebufferTarget::SetClearDepth(GLdouble depth)
{
	Originals::gl_core::ClearDepth(depth);
}

void DrawFramebufferTarget::SetClearDepth(GLfloat depth)
{
	//Originals::gl_core::ClearDepthf(depth);
	SetClearDepth(GLdouble(depth));
}

void DrawFramebufferTarget::SetClearStencil(GLint s)
{
	Originals::gl_core::ClearStencil(s);
}

static constexpr GLboolean to_gl(bool x)
{
	return x ? GL_TRUE : GL_FALSE;
}

void DrawFramebufferTarget::SetColorMask(bool red, bool green, bool blue, bool alpha)
{
	Originals::gl_core::ColorMask(to_gl(red), to_gl(green), to_gl(blue), to_gl(alpha));
}

void DrawFramebufferTarget::SetColorMask(GLuint buffer, bool red, bool green, bool blue, bool alpha)
{
	Originals::gl_core::ColorMaski(buffer, to_gl(red), to_gl(green), to_gl(blue), to_gl(alpha));
}

void DrawFramebufferTarget::SetDepthMask(bool depth)
{
	Originals::gl_core::DepthMask(to_gl(depth));
}

void DrawFramebufferTarget::SetStencilMask(GLuint mask)
{
	SetStencilMask(GL_FRONT_AND_BACK, mask);
}

void DrawFramebufferTarget::SetStencilMask(GLenum face, GLuint mask)
{
	Originals::gl_core::StencilMaskSeparate(face, mask);
}
