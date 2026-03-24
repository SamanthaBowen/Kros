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

#include "OpenglImageHandle.hpp"

#include <OgreGL3PlusTexture.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

namespace
{
	ImageHandle&& CheckedForOpengl(ImageHandle&& image)
	{
		if (image.GetGraphicsApi() == GraphicsApi::Opengl)
			return move(image);
		else
			throw invalid_argument("OpenGL Texture Handle must hold OpenGL texture.");
	}
}

OpenglImageHandle::OpenglImageHandle(ImageHandle other) :
	ImageHandle(CheckedForOpengl(move(other)))
{
}

GLuint OpenglImageHandle::GetId() const
{
	return static_pointer_cast<Ogre::GLTextureCommon>(mOgre)->getGLID();
}

GLenum OpenglImageHandle::GetTarget() const
{
	switch (GetFormat().Shape.Type)
	{
		case ImageType::_1d:
			return GL_TEXTURE_1D;
		case ImageType::_2d:
			return GL_TEXTURE_2D;
		case ImageType::_3d:
			return GL_TEXTURE_3D;
	}

	throw invalid_argument("Invalid Enum Value");
}
