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

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

inline static ReadFramebufferTarget GetReadFramebufferTarget()
{
	return Context::GetCurrent()->GetFramebufferLayer()->GetReadFramebufferTarget();
}

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return Context::GetCurrent()->GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glCompressedTexImage1D(GLenum target, GLint level, GLenum internalFormat, GLsizei width, GLint border, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedImage1D(target, internalFormat, width, border, imageSize, data);
	}

	void glCompressedTexImage2D(GLenum target, GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedImage2D(target, internalFormat, width, height, border, imageSize, data);
	}

	void glCompressedTexImage3D(GLenum target, GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedImage3D(target, internalFormat, width, height, depth, border, imageSize, data);
	}

	void glCopyTexImage1D(GLenum target, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLint border)
	{
		GetReadFramebufferTarget().CopyToTextureImage1d(GetTextureTarget(target), level, internalFormat, x, y, width, border);
	}

	void glCopyTexImage2D(GLenum target, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border)
	{
		GetReadFramebufferTarget().CopyToTextureImage2d(GetTextureTarget(target), level, internalFormat, x, y, width, height, border);
	}

	void glGetCompressedTexImage(GLenum target, GLint lod, GLvoid *img)
	{
		GetTextureTarget(target).GetCompressedImage(lod, img);
	}

	void glGetnCompressedTexImage(GLenum target, GLint lod, GLsizei bufSize, GLvoid *img)
	{
		GetTextureTarget(target).GetCompressedImage(lod, bufSize, img);
	}

	void glGetTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLvoid *img)
	{
		GetTextureTarget(target).GetImage(level, format, type, img);
	}

	void glGetnTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLsizei bufSize, GLvoid *img)
	{
		GetTextureTarget(target).GetImage(level, format, type, bufSize, img);
	}

	// TODO: glTexImage*Multisample Variants

	void glTexImage1D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage1d(level, internalFormat, width, border, format, type, data);
	}

	void glTexImage2D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage2d(level, internalFormat, width, height, border, format, type, data);
	}

	void glTexImage3D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage3d(level, internalFormat, width, height, depth, border, format, type, data);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCompressedTexImage1D);
DEFINE_PROCEDURE(glCompressedTexImage2D);
DEFINE_PROCEDURE(glCompressedTexImage3D);
DEFINE_PROCEDURE(glCopyTexImage1D);
DEFINE_PROCEDURE(glCopyTexImage2D);
DEFINE_PROCEDURE(glGetCompressedTexImage);
DEFINE_PROCEDURE(glGetnCompressedTexImage);
DEFINE_PROCEDURE(glGetTexImage);
DEFINE_PROCEDURE(glGetnTexImage);
DEFINE_PROCEDURE(glTexImage1D);
DEFINE_PROCEDURE(glTexImage2D);
DEFINE_PROCEDURE(glTexImage3D);
