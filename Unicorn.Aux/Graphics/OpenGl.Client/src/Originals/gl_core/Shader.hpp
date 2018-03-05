#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Shader_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Shader_hpp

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
		// Shader
		DECLARE_ORIGINAL_GL(CompileShader);
		DECLARE_ORIGINAL_GL(CreateShader);
		DECLARE_ORIGINAL_GL(DeleteShader);
		DECLARE_ORIGINAL_GL(GetShaderiv);
		DECLARE_ORIGINAL_GL(GetShaderSource);
		DECLARE_ORIGINAL_GL(ShaderSource);
		DECLARE_ORIGINAL_GL(SpecializeShader);
	}
}
}
}
}
}
}

#endif
