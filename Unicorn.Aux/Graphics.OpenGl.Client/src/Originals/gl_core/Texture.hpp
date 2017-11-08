#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Texture_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Texture_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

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
namespace Originals
{
	namespace gl_core
	{
		// General
		DECLARE_ORIGINAL_GL(ActiveTexture);
		DECLARE_ORIGINAL_GL(BindTexture);
		DECLARE_ORIGINAL_GL(DeleteTextures);
		DECLARE_ORIGINAL_GL(GenTextures);
		DECLARE_ORIGINAL_GL(TexBuffer);
		DECLARE_ORIGINAL_GL(TexParameterf);
		DECLARE_ORIGINAL_GL(TexParameteri);
		DECLARE_ORIGINAL_GL(PixelStoref);
		DECLARE_ORIGINAL_GL(PixelStorei);

		// Image
		DECLARE_ORIGINAL_GL(TexImage1D);
		DECLARE_ORIGINAL_GL(TexImage2D);
		DECLARE_ORIGINAL_GL(TexImage3D);

		// Sub Image
		DECLARE_ORIGINAL_GL(CompressedTexSubImage2D);
		DECLARE_ORIGINAL_GL(CompressedTexSubImage3D);
		DECLARE_ORIGINAL_GL(TexSubImage2D);
		DECLARE_ORIGINAL_GL(TexSubImage3D);

		// Sampler
		DECLARE_ORIGINAL_GL(BindSampler);

		// Storage
		DECLARE_ORIGINAL_GL(TexStorage2D);
		DECLARE_ORIGINAL_GL(TexStorage3D);
	}
}
}
}
}
}
}

#endif
