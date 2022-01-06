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
