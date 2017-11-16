#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TextureLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TextureLayer_hpp

#include <memory>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Unicorn/Utils/array_view.hpp>

#include "Sampler.hpp"
#include "Texture.hpp"
#include "TextureTarget.hpp"
#include "TextureTargetName.hpp"
#include "TextureUnit.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
	class Context;

	class TextureLayer
	{
		friend class detail::Context;
		friend class detail::Texture;
		friend class detail::TextureTarget;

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

			TextureLayer() = default;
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
}

#endif
