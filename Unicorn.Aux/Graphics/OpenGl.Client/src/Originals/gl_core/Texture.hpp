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
		DECLARE_ORIGINAL_GL(GenerateMipmap);
		DECLARE_ORIGINAL_GL(TexBuffer);
		DECLARE_ORIGINAL_GL(PixelStoref);
		DECLARE_ORIGINAL_GL(PixelStorei);

		// Parameters
		DECLARE_ORIGINAL_GL(GetTexParameterfv);
		DECLARE_ORIGINAL_GL(GetTexParameteriv);
		DECLARE_ORIGINAL_GL(TexParameterf);
		DECLARE_ORIGINAL_GL(TexParameteri);
		DECLARE_ORIGINAL_GL(GetTexLevelParameterfv);
		DECLARE_ORIGINAL_GL(GetTexLevelParameteriv);

		// Image
		DECLARE_ORIGINAL_GL(GetCompressedTexImage);
		DECLARE_ORIGINAL_GL(GetnCompressedTexImage);
		DECLARE_ORIGINAL_GL(GetTexImage);
		DECLARE_ORIGINAL_GL(GetnTexImage);
		DECLARE_ORIGINAL_GL(CompressedTexImage1D);
		DECLARE_ORIGINAL_GL(CompressedTexImage2D);
		DECLARE_ORIGINAL_GL(CompressedTexImage3D);
		DECLARE_ORIGINAL_GL(CopyTexImage1D);
		DECLARE_ORIGINAL_GL(CopyTexImage2D);
		DECLARE_ORIGINAL_GL(TexImage1D);
		DECLARE_ORIGINAL_GL(TexImage2D);
		DECLARE_ORIGINAL_GL(TexImage3D);

		// Sub Image
		DECLARE_ORIGINAL_GL(CompressedTexSubImage1D);
		DECLARE_ORIGINAL_GL(CompressedTexSubImage2D);
		DECLARE_ORIGINAL_GL(CompressedTexSubImage3D);
		DECLARE_ORIGINAL_GL(CopyTexSubImage1D);
		DECLARE_ORIGINAL_GL(CopyTexSubImage2D);
		DECLARE_ORIGINAL_GL(CopyTexSubImage3D);
		DECLARE_ORIGINAL_GL(TexSubImage1D);
		DECLARE_ORIGINAL_GL(TexSubImage2D);
		DECLARE_ORIGINAL_GL(TexSubImage3D);

		// Sampler
		DECLARE_ORIGINAL_GL(BindSampler);
		DECLARE_ORIGINAL_GL(BindSamplers);
		DECLARE_ORIGINAL_GL(DeleteSamplers);
		DECLARE_ORIGINAL_GL(GenSamplers);
		DECLARE_ORIGINAL_GL(IsSampler);
		DECLARE_ORIGINAL_GL(SamplerParameterf);
		DECLARE_ORIGINAL_GL(SamplerParameterfv);
		DECLARE_ORIGINAL_GL(SamplerParameteri);
		DECLARE_ORIGINAL_GL(SamplerParameteriv);
		DECLARE_ORIGINAL_GL(SamplerParameterIiv);
		DECLARE_ORIGINAL_GL(SamplerParameterIuiv);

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
