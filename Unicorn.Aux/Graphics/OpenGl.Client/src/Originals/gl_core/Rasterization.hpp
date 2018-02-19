#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Rasterization_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Rasterization_hpp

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
		// Rasterization
		DECLARE_ORIGINAL_GL(CullFace);
		DECLARE_ORIGINAL_GL(FrontFace);
		DECLARE_ORIGINAL_GL(PointSize);
		DECLARE_ORIGINAL_GL(PolygonMode);
		DECLARE_ORIGINAL_GL(PolygonOffset);
	}
}
}
}
}
}
}

#endif
