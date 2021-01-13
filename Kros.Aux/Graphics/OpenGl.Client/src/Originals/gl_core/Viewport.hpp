#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Viewport_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Viewport_hpp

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
		// Viewport
		DECLARE_ORIGINAL_GL(ClipControl);
		DECLARE_ORIGINAL_GL(DepthRange);
		DECLARE_ORIGINAL_GL(DepthRangef);
		DECLARE_ORIGINAL_GL(DepthRangeIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexed);
		DECLARE_ORIGINAL_GL(ScissorIndexedv);
		DECLARE_ORIGINAL_GL(ViewportIndexedf);
		DECLARE_ORIGINAL_GL(ViewportIndexedfv);
	}
}
}
}
}
}
}

#endif
