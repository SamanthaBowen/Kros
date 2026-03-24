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

#include "TextureTarget.hpp"

#include <iostream>

#include "Originals/gl_core/Texture.hpp"
#include "TextureLayer.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void TextureTarget::SetCurrentTexture(Texture texture)
{
	auto layer = texture.mLayer;

	if (!texture.GetIsDefault())
	{
		if (layer->mTextureInfos[texture.Id].Type == TextureTargetName::Uninitialized)
			layer->mTextureInfos[texture.Id].Type = Name;
		else if (layer->mTextureInfos[texture.Id].Type != Name)
		{
			// TODO: Error
		}
	}

	Originals::gl_core::BindTexture(GLenum(Name), texture.Id);
}

void TextureTarget::GetParameter(GLenum pname, GLfloat (&value)[])
{
	Originals::gl_core::GetTexParameterfv(GLenum(Name), pname, &value[0]);
}

void TextureTarget::GetParameter(GLenum pname, GLint (&value)[])
{
	Originals::gl_core::GetTexParameteriv(GLenum(Name), pname, &value[0]);
}

void TextureTarget::GetLevelParameter(GLint level, GLenum pname, GLfloat (&value)[])
{
	Originals::gl_core::GetTexLevelParameterfv(GLenum(Name), level, pname, &value[0]);
}

void TextureTarget::GetLevelParameter(GLint level, GLenum pname, GLint (&value)[])
{
	Originals::gl_core::GetTexLevelParameteriv(GLenum(Name), level, pname, &value[0]);
}

void TextureTarget::SetParameter(GLenum pname, GLint value)
{
	Originals::gl_core::TexParameteri(GLenum(Name), pname, value);
}

void TextureTarget::SetParameter(GLenum pname, GLfloat value)
{
	Originals::gl_core::TexParameterf(GLenum(Name), pname, value);
}

void TextureTarget::GetImage(GLint level, GLenum format, GLenum type, GLvoid *img)
{
	Originals::gl_core::GetTexImage(GLenum(Name), level, format, type, img);
}

void TextureTarget::GetImage(GLint level, GLenum format, GLenum type, GLsizei bufSize, GLvoid *img)
{
	Originals::gl_core::GetnTexImage(GLenum(Name), level, format, type, bufSize, img);
}

void TextureTarget::GetCompressedImage(GLint lod, GLvoid *img)
{
	Originals::gl_core::GetCompressedTexImage(GLenum(Name), lod, img);
}

void TextureTarget::GetCompressedImage(GLint lod, GLsizei bufSize, GLvoid *img)
{
	Originals::gl_core::GetnCompressedTexImage(GLenum(Name), lod, bufSize, img);
}

void TextureTarget::SetImage1d(GLint level, GLint internalFormat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexImage1D(GLenum(Name), level, internalFormat, width, border, format, type, data);
}

void TextureTarget::SetImage2d(GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexImage2D(GLenum(Name), level, internalFormat, width, height, border, format, type, data);
}

void TextureTarget::SetImage3d(GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexImage3D(GLenum(Name), level, internalFormat, width, height, depth, border, format, type, data);
}

void TextureTarget::SetCompressedImage1D(GLint level, GLenum internalFormat, GLsizei width, GLint border, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexImage1D(GLenum(Name), level, internalFormat, width, border, imageSize, data);
}

void TextureTarget::SetCompressedImage2D(GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexImage2D(GLenum(Name), level, internalFormat, width, height, border, imageSize, data);
}

void TextureTarget::SetCompressedImage3D(GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexImage3D(GLenum(Name), level, internalFormat, width, height, depth, border, imageSize, data);
}

void TextureTarget::SetSubImage1d(GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexSubImage1D(GLenum(Name), level, xoffset, width, format, type, data);
}

void TextureTarget::SetSubImage2d(GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexSubImage2D(GLenum(Name), level, xoffset, yoffset, width, height, format, type, data);
}

void TextureTarget::SetSubImage3d(GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *data)
{
	Originals::gl_core::TexSubImage3D(GLenum(Name), level, xoffset, yoffset, zoffset, width, height, depth, format, type, data);
}

void TextureTarget::SetCompressedSubImage1d(GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexSubImage1D(GLenum(Name), level, xoffset, width, format, imageSize, data);
}

void TextureTarget::SetCompressedSubImage2d(GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexSubImage2D(GLenum(Name), level, xoffset, yoffset, width, height, format, imageSize, data);
}

void TextureTarget::SetComrpessedSubImage3d(GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid *data)
{
	Originals::gl_core::CompressedTexSubImage2D(GLenum(Name), level, xoffset, yoffset, width, height, format, imageSize, data);
}

void TextureTarget::SetStorage2d(GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
{
	Originals::gl_core::TexStorage2D(GLenum(Name), levels, internalformat, width, height);
}

void TextureTarget::SetStorage3d(GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)
{
	Originals::gl_core::TexStorage3D(GLenum(Name), levels, internalformat, width, height, depth);
}

void TextureTarget::SetBuffer(GLenum internalFormat, BufferObject buffer)
{
	Originals::gl_core::TexBuffer(GLenum(Name), internalFormat, buffer.Id);
}

void TextureTarget::GenerateMipmaps()
{
	Originals::gl_core::GenerateMipmap(GLenum(Name));
}
