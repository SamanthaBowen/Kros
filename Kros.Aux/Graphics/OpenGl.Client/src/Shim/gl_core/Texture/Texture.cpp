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

#include <Kros/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Plusplus;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline TextureLayer *GetTextureLayer()
{
	return GetContext()->GetTextureLayer();
}

inline static TextureUnit GetTextureUnitByName(GLenum name)
{
	return GetTextureLayer()->GetTextureUnitByName(name);
}

inline static Texture GetTexture(GLuint id)
{
	return GetTextureLayer()->GetTexture(id);
}

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glActiveTexture(GLenum texture)
	{
		GetTextureLayer()->SetActiveTextureUnit(GetTextureUnitByName(texture));
	}

	void glBindTexture(GLenum target, GLuint texture)
	{
		GetTextureTarget(target).SetCurrentTexture(GetTexture(texture));
	}

	void glDeleteTextures(GLsizei n, const GLuint *textures)
	{
		GetTextureLayer()->DeleteTextures(array_view(textures, n));
	}

	void glGenTextures(GLsizei n, GLuint *textures)
	{
		GetTextureLayer()->CreateTextures(n, as_array(textures));
	}

	void glGenerateMipmap(GLenum target)
	{
		GetTextureTarget(target).GenerateMipmaps();
	}

	void glTexBuffer(GLenum target, GLenum internalFormat, GLuint buffer)
	{
		auto bufferObj = GetContext()->GetBufferObjectLayer()->GetBufferObject(buffer);

		GetTextureTarget(target).SetBuffer(internalFormat, bufferObj);
	}

	void glPixelStoref(GLenum pname, GLfloat param)
	{
		GetTextureLayer()->SetPixelStorageMode(pname, param);
	}

	void glPixelStorei(GLenum pname, GLint param)
	{
		GetTextureLayer()->SetPixelStorageMode(pname, param);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glActiveTexture);
DEFINE_PROCEDURE(glBindTexture);
DEFINE_PROCEDURE(glDeleteTextures);
DEFINE_PROCEDURE(glGenTextures);
DEFINE_PROCEDURE(glGenerateMipmap);
DEFINE_PROCEDURE(glTexBuffer);
DEFINE_PROCEDURE(glPixelStoref);
DEFINE_PROCEDURE(glPixelStorei);
