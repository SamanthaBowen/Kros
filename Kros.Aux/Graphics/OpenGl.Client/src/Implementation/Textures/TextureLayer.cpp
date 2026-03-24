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

#include "TextureLayer.hpp"

#include <iostream>
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Texture.hpp"

using namespace std;
using namespace Kros::Utils;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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
