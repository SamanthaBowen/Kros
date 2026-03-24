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
	void glTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetSubImage1d(level, xoffset, width, format, type, data);
	}

	void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetSubImage2d(level, xoffset, yoffset, width, height, format, type, data);
	}

	void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetSubImage3d(level, xoffset, yoffset, zoffset, width, height, depth, format, type, data);
	}

	void glCompressedTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedSubImage1d(level, xoffset, width, format, imageSize, data);
	}

	void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedSubImage2d(level, xoffset, yoffset, width, height, format, imageSize, data);
	}

	void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetComrpessedSubImage3d(level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
	}

	void glCopyTexSubImage1D(GLenum target, GLint level, GLint xoffset, GLint x, GLint y, GLsizei width)
	{
		GetReadFramebufferTarget().CopyToTextureSubImage1d(GetTextureTarget(target), level, xoffset, x, y, width);
	}

	void glCopyTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint x, GLint y, GLsizei width, GLsizei height)
	{
		GetReadFramebufferTarget().CopyToTextureSubImage2d(GetTextureTarget(target), level, xoffset, yoffset, x, y, width, height);
	}

	void glCopyTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLint x, GLint y, GLsizei width, GLsizei height)
	{
		GetReadFramebufferTarget().CopyToTextureSubImage3d(GetTextureTarget(target), level, xoffset, yoffset, zoffset, x, y, width, height);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexSubImage1D);
DEFINE_PROCEDURE(glTexSubImage2D);
DEFINE_PROCEDURE(glTexSubImage3D);
DEFINE_PROCEDURE(glCompressedTexSubImage1D);
DEFINE_PROCEDURE(glCompressedTexSubImage2D);
DEFINE_PROCEDURE(glCompressedTexSubImage3D);
DEFINE_PROCEDURE(glCopyTexSubImage1D);
DEFINE_PROCEDURE(glCopyTexSubImage2D);
DEFINE_PROCEDURE(glCopyTexSubImage3D);
