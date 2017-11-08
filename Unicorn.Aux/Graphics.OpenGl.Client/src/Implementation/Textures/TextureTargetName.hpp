#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TextureTargetName_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TextureTargetName_hpp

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
}

#endif
