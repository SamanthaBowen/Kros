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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TextureTargetName_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TextureTargetName_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	enum class TextureTargetName :
		GLenum
	{
		Uninitialized = 0,
		_1d = GL_TEXTURE_1D,
		_2d = GL_TEXTURE_2D,
		_3d = GL_TEXTURE_3D,
		Rectangle = GL_TEXTURE_RECTANGLE,
		Buffer = GL_TEXTURE_BUFFER,
		CubeMap = GL_TEXTURE_CUBE_MAP,
		_1dArray = GL_TEXTURE_1D_ARRAY,
		_2dArray = GL_TEXTURE_2D_ARRAY,
		CubeMapArray = GL_TEXTURE_CUBE_MAP_ARRAY,
		_2dMultisample = GL_TEXTURE_2D_MULTISAMPLE,
		_2dMultisampleArray = GL_TEXTURE_2D_MULTISAMPLE_ARRAY,
	};

	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_1d, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_2d, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_3d, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::Rectangle, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::Buffer, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::CubeMap, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_1dArray, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_2dArray, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::CubeMapArray, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_2dMultisample, "Unable to use reserved 0 value for enum.");
	static_assert(TextureTargetName::Uninitialized != TextureTargetName::_2dMultisampleArray, "Unable to use reserved 0 value for enum.");
}
}
}
}

#endif
