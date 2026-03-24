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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TextureTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TextureTarget_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "Texture.hpp"
#include "TextureTargetName.hpp"
#include "../BufferObjects/BufferObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TextureLayer;

	class TextureTarget
	{
		friend class OpenGl::TextureLayer;

		public:
			TextureTargetName Name;

			// TODO: GetCurrentTexture
			void SetCurrentTexture(Texture texture);

			// TODO: glGetTexParameter vs glGetTexParameterI?
			void GetParameter(GLenum pname, GLfloat (&value)[]);
			void GetParameter(GLenum pname, GLint (&value)[]);
			void SetParameter(GLenum pname, GLint value);
			void SetParameter(GLenum pname, GLfloat value);

			void GetLevelParameter(GLint level, GLenum pname, GLfloat (&value)[]);
			void GetLevelParameter(GLint level, GLenum pname, GLint (&value)[]);

			void GetImage(GLint level, GLenum format, GLenum type, GLvoid *img);
			void GetImage(GLint level, GLenum format, GLenum type, GLsizei bufSize, GLvoid *img);
			void GetCompressedImage(GLint lod, GLvoid *img);
			void GetCompressedImage(GLint lod, GLsizei bufSize, GLvoid *img);

			// TODO: vec1<GLsizei>, vec2<GLsizei>, vec3<GLsizei>
			// TODO: Set{Compressed}{Sub}Image{1D,2D,3D}{Multisample}
			void SetImage1d(GLint level, GLint internalFormat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid *data);
			void SetImage2d(GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *data);
			void SetImage3d(GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *data);

			void SetCompressedImage1D(GLint level, GLenum internalFormat, GLsizei width, GLint border, GLsizei imageSize, const GLvoid *data);
			void SetCompressedImage2D(GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLint border, GLsizei imageSize, const GLvoid *data);
			void SetCompressedImage3D(GLint level, GLenum internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLsizei imageSize, const GLvoid *data);

			void SetSubImage1d(GLint level, GLint xoffset, GLsizei width, GLenum format, GLenum type, const GLvoid *data);
			void SetSubImage2d(GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *data);
			void SetSubImage3d(GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *data);

			void SetCompressedSubImage1d(GLint level, GLint xoffset, GLsizei width, GLenum format, GLsizei imageSize, const GLvoid *data);
			void SetCompressedSubImage2d(GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid *data);
			void SetComrpessedSubImage3d(GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid *data);

			// TODO: SetStorage{1D,2D,3D}{Multisample}
			void SetStorage2d(GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height);
			void SetStorage3d(GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth);

			// TODO: Invalidate{Sub}Image

			// TODO: SetBuffer{Range}
			void SetBuffer(GLenum internalFormat, BufferObject buffer);

			void GenerateMipmaps();
		private:
			static constexpr GLenum GetBindingName(TextureTargetName name);

			const GLenum mBindingName;

			constexpr TextureTarget(TextureTargetName name);
			constexpr TextureTarget(TextureTargetName name, GLenum bindingName);
	};

	constexpr GLenum TextureTarget::GetBindingName(TextureTargetName name)
	{
		switch (name)
		{
			case TextureTargetName::Uninitialized:
				return 0;
			case TextureTargetName::_1d:
				return GL_TEXTURE_BINDING_1D;
			case TextureTargetName::_2d:
				return GL_TEXTURE_BINDING_2D;
			case TextureTargetName::_3d:
				return GL_TEXTURE_BINDING_3D;
			case TextureTargetName::Rectangle:
				return GL_TEXTURE_BINDING_RECTANGLE;
			case TextureTargetName::Buffer:
				return GL_TEXTURE_BINDING_BUFFER;
			case TextureTargetName::CubeMap:
				return GL_TEXTURE_BINDING_CUBE_MAP;
			case TextureTargetName::_1dArray:
				return GL_TEXTURE_BINDING_1D_ARRAY;
			case TextureTargetName::_2dArray:
				return GL_TEXTURE_BINDING_2D_ARRAY;
			case TextureTargetName::CubeMapArray:
				return GL_TEXTURE_BINDING_CUBE_MAP_ARRAY;
			case TextureTargetName::_2dMultisample:
				return GL_TEXTURE_BINDING_2D_MULTISAMPLE;
			case TextureTargetName::_2dMultisampleArray:
				return GL_TEXTURE_2D_MULTISAMPLE_ARRAY;
		}

		return 0;
	}

	constexpr TextureTarget::TextureTarget(TextureTargetName name, GLenum bindingName) :
		Name(name),
		mBindingName(bindingName)
	{
	}

	constexpr TextureTarget::TextureTarget(TextureTargetName name) :
		TextureTarget(name, GetBindingName(name))
	{
	}
}
}
}
}

#endif
