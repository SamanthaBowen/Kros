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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TextureLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TextureLayer_hpp

#include <memory>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Kros/Utils/array_view.hpp>

#include "Sampler.hpp"
#include "Texture.hpp"
#include "TextureTarget.hpp"
#include "TextureTargetName.hpp"
#include "TextureUnit.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class TextureLayer
	{
		friend class OpenGl::Context;
		friend class OpenGl::Texture;
		friend class OpenGl::TextureTarget;

		public:
			// TODO: GetPixelStorageMode
			void SetPixelStorageMode(GLenum pname, GLint value);
			void SetPixelStorageMode(GLenum pname, GLfloat value);

			bool GetIsSeamlessCubeMapEnabled();
			void SetIsSeamlessCubeMapEnabled(bool enabled);

			// TODO: ? GetMaxCombinedTextureUnits();
			constexpr TextureUnit GetTextureUnitById(GLuint id);
			constexpr TextureUnit GetTextureUnitByName(GLenum name);
			// TODO: TextureUnit GetTextureUnit(GLuint index);
			// TODO: TextureUnit GetActiveTextureUnit();
			void SetActiveTextureUnit(TextureUnit textureUnit);

			void CreateTextures(GLsizei n, GLuint (&out)[]);
			void DeleteTextures(Utils::array_view<GLuint> textures);
			// TODO: bool IsTexture(GLuint id);
			constexpr Texture GetTexture(GLuint id);

			constexpr TextureTarget GetTextureTarget(TextureTargetName name);
			// TODO: void BindTextures(GLuint textureUnitsFirst, GLuint textureUnitsCount, array_view<Texture> textures);

			void CreateSamplers(GLsizei n, GLuint (&out)[]);
			void DeleteSamplers(Utils::array_view<GLuint> samplers);
			// TODO: bool IsSampler(GLuint id);
			constexpr Sampler GetSampler(GLuint id);
		private:
			struct TextureInfo
			{
				bool Valid;
				TextureTargetName Type;

				constexpr TextureInfo() :
					Valid(false),
					Type(TextureTargetName::Uninitialized)
				{
				}
			};

			std::vector<TextureInfo> mTextureInfos;

			TextureLayer();
	};

	constexpr TextureUnit TextureLayer::GetTextureUnitById(GLuint id)
	{
		// TODO: Check if valid.
		return TextureUnit(id, GLenum(GL_TEXTURE0 + id));
	}

	constexpr TextureUnit TextureLayer::GetTextureUnitByName(GLenum name)
	{
		// TODO: Check if valid.
		return TextureUnit(GLuint(name - GL_TEXTURE0), name);
	}

	constexpr Texture TextureLayer::GetTexture(GLuint id)
	{
		// TODO: Check if valid.
		return Texture(this, id);
	}

	constexpr TextureTarget TextureLayer::GetTextureTarget(TextureTargetName name)
	{
		// TODO: Check if valid.
		return TextureTarget(name);
	}

	constexpr Sampler TextureLayer::GetSampler(GLuint id)
	{
		// TODO: Check if valid.
		return Sampler(id);
	}
}
}
}
}

#endif
