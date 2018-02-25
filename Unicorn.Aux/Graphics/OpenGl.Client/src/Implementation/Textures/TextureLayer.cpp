#include "TextureLayer.hpp"

#include <iostream>
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

TextureLayer::TextureLayer()
{
	// Add default texture.
	mTextureInfos.resize(1);
	mTextureInfos[0].Valid = true;
}

void TextureLayer::SetPixelStorageMode(GLenum pname, GLint value)
{
	Originals::gl_core::PixelStorei(pname, value);
}

void TextureLayer::SetPixelStorageMode(GLenum pname, GLfloat value)
{
	Originals::gl_core::PixelStoref(pname, value);
}

bool TextureLayer::GetIsSeamlessCubeMapEnabled()
{
	return Originals::gl_core::IsEnabled(GL_TEXTURE_CUBE_MAP_SEAMLESS);
}

void TextureLayer::SetIsSeamlessCubeMapEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	else
		Originals::gl_core::Disable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
}

void TextureLayer::SetActiveTextureUnit(TextureUnit textureUnit)
{
	Originals::gl_core::ActiveTexture(textureUnit.Name);
}

void TextureLayer::CreateTextures(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenTextures(n, &out[0]);

	for (GLuint textureId : array_view(out, n))
	{
		if (mTextureInfos.size() <= textureId)
			mTextureInfos.resize(textureId + 1);

		mTextureInfos[textureId].Valid = true;
	}
}

void TextureLayer::DeleteTextures(array_view<GLuint> textures)
{
	Originals::gl_core::DeleteTextures(textures.size(), textures.data());

	for (GLuint textureId : textures)
		mTextureInfos[textureId].Valid = false;

	while (!mTextureInfos.empty() && !mTextureInfos.rbegin()->Valid)
		mTextureInfos.pop_back();
}

void TextureLayer::CreateSamplers(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenSamplers(n, &out[0]);
}

void TextureLayer::DeleteSamplers(array_view<GLuint> samplers)
{
	Originals::gl_core::DeleteSamplers(samplers.size(), samplers.data());
}
