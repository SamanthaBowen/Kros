#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Context_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Context_hpp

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
		// Context
		DECLARE_ORIGINAL_GL(DebugMessageCallback);
		DECLARE_ORIGINAL_GL(DebugMessageControl);
		DECLARE_ORIGINAL_GL(GetGraphicsResetStatus);

		// Error
		DECLARE_ORIGINAL_GL(GetError);
	}
}
}
}
}
}
}

#endif
