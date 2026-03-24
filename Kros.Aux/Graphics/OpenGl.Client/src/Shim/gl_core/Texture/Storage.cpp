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

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return Context::GetCurrent()->GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	// TODO: glTexStorage* Variants

	void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
	{
		GetTextureTarget(target).SetStorage2d(levels, internalformat, width, height);
	}

	void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)
	{
		GetTextureTarget(target).SetStorage3d(levels, internalformat, width, height, depth);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexStorage2D);
DEFINE_PROCEDURE(glTexStorage3D);
