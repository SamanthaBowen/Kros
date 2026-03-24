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

#include "ReadFramebufferTarget.hpp"

#include "Originals/gl_core/Framebuffer.hpp"
#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void ReadFramebufferTarget::ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *data)
{
	Originals::gl_core::ReadPixels(x, y, width, height, format, type, data);
}

void ReadFramebufferTarget::CopyToTextureImage1d(TextureTarget textureTarget, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLint border)
{
	Originals::gl_core::CopyTexImage1D(GLenum(textureTarget.Name), level, internalFormat, x, y, width, border);
}

void ReadFramebufferTarget::CopyToTextureImage2d(TextureTarget textureTarget, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)
{
	Originals::gl_core::CopyTexImage2D(GLenum(textureTarget.Name), level, internalFormat, x, y, width, height, border);
}

void ReadFramebufferTarget::CopyToTextureSubImage1d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint x, GLint y, GLsizei width)
{
	Originals::gl_core::CopyTexSubImage1D(GLenum(textureTarget.Name), level, xOffset, x, y, width);
}

void ReadFramebufferTarget::CopyToTextureSubImage2d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint yOffset, GLint x, GLint y, GLsizei width, GLsizei height)
{
	Originals::gl_core::CopyTexSubImage2D(GLenum(textureTarget.Name), level, xOffset, yOffset, x, y, width, height);
}

void ReadFramebufferTarget::CopyToTextureSubImage3d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint yOffset, GLint zOffset, GLint x, GLint y, GLsizei width, GLsizei height)
{
	Originals::gl_core::CopyTexSubImage3D(GLenum(textureTarget.Name), level, xOffset, yOffset, zOffset, x, y, width, height);
}
