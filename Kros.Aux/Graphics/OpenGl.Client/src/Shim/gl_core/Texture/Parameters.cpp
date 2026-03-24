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

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat *params)
	{
		GetTextureTarget(target).GetParameter(pname, *reinterpret_cast<GLfloat (*)[]>(params));
	}

	void glGetTexParameteriv(GLenum target, GLenum pname, GLint *params)
	{
		GetTextureTarget(target).GetParameter(pname, *reinterpret_cast<GLint (*)[]>(params));
	}

	void glTexParameterf(GLenum target, GLenum pname, GLfloat param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glTexParameteri(GLenum target, GLenum pname, GLint param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat *params)
	{
		GetTextureTarget(target).GetLevelParameter(level, pname, *reinterpret_cast<GLfloat (*)[]>(params));
	}

	void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint *params)
	{
		GetTextureTarget(target).GetLevelParameter(level, pname, *reinterpret_cast<GLint (*)[]>(params));
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetTexParameterfv);
DEFINE_PROCEDURE(glGetTexParameteriv);
DEFINE_PROCEDURE(glTexParameterf);
DEFINE_PROCEDURE(glTexParameteri);
DEFINE_PROCEDURE(glGetTexLevelParameterfv);
DEFINE_PROCEDURE(glGetTexLevelParameteriv);
