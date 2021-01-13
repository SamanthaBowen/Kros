#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_PostFragment_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_PostFragment_hpp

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
		// Post Fragment
		DECLARE_ORIGINAL_GL(BlendColor);
		DECLARE_ORIGINAL_GL(BlendEquationSeparate);
		DECLARE_ORIGINAL_GL(BlendEquationSeparatei);
		DECLARE_ORIGINAL_GL(BlendFunc);
		DECLARE_ORIGINAL_GL(BlendFunci);
		DECLARE_ORIGINAL_GL(BlendFuncSeparate);
		DECLARE_ORIGINAL_GL(BlendFuncSeparatei);
		DECLARE_ORIGINAL_GL(DepthFunc);
		DECLARE_ORIGINAL_GL(LogicOp);
		DECLARE_ORIGINAL_GL(StencilFunc);
		DECLARE_ORIGINAL_GL(StencilFuncSeparate);
		DECLARE_ORIGINAL_GL(StencilOp);
		DECLARE_ORIGINAL_GL(StencilOpSeparate);
	}
}
}
}
}
}
}

#endif
