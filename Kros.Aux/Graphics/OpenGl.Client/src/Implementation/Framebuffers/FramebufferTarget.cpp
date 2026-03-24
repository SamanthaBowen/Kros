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

#include "FramebufferTarget.hpp"

#include <cassert>
#include <iostream>

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

Framebuffer FramebufferTarget::GetCurrent()
{
	if (mCurrent)
		return Framebuffer(*mCurrent);
	else
	{
		GLuint framebuffer;
		OriginalGet(mBindingName, &framebuffer);
		return Framebuffer(framebuffer);
	}
}

void FramebufferTarget::SetCurrent(Framebuffer framebuffer)
{
	Originals::gl_core::BindFramebuffer(Name, framebuffer.Id);

	if (mCurrent)
		OriginalGet(mBindingName, mCurrent);
}

GLenum FramebufferTarget::CheckStatus()
{
	return Originals::gl_core::CheckFramebufferStatus(Name);
}

void FramebufferTarget::AttachTexture(GLenum attachment, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture(Name, attachment, texture.Id, level);
}

void FramebufferTarget::AttachTexture1D(GLenum attachment, GLenum textarget, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture1D(Name, attachment, textarget, texture.Id, level);
}

void FramebufferTarget::AttachTexture2D(GLenum attachment, GLenum textarget, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture2D(Name, attachment, textarget, texture.Id, level);
}

void FramebufferTarget::AttachTexture3D(GLenum attachment, GLenum textarget, Texture texture, GLint level, GLint layer)
{
	Originals::gl_core::FramebufferTexture3D(Name, attachment, textarget, texture.Id, level, layer);
}

void FramebufferTarget::AttachTextureLayer(GLenum attachment, Texture texture, GLint level, GLint layer)
{
	Originals::gl_core::FramebufferTextureLayer(Name, attachment, texture.Id, level, layer);
}

void FramebufferTarget::AttachRenderbuffer(GLenum attachment, RenderbufferTarget renderbufferTarget, Renderbuffer renderbuffer)
{
	Originals::gl_core::FramebufferRenderbuffer(Name, attachment, renderbufferTarget.Name, renderbuffer.Id);
}

void FramebufferTarget::SetBuffers(GLenum mode)
{
	switch (Name)
	{
		case GL_DRAW_FRAMEBUFFER:
			Originals::gl_core::DrawBuffer(mode);
			break;
		case GL_READ_FRAMEBUFFER:
			Originals::gl_core::ReadBuffer(mode);
			break;
		default:
			// TODO: Error
			break;
	}
}
