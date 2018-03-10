#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Draw_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Draw_hpp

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
		DECLARE_ORIGINAL_GL(DrawArraysInstancedBaseInstance);
		DECLARE_ORIGINAL_GL(DrawArraysIndirect);

		DECLARE_ORIGINAL_GL(DrawElements);
		DECLARE_ORIGINAL_GL(DrawElementsBaseVertex);

		DECLARE_ORIGINAL_GL(DrawRangeElements);
		DECLARE_ORIGINAL_GL(DrawRangeElementsBaseVertex);

		DECLARE_ORIGINAL_GL(MultiDrawArrays);
		DECLARE_ORIGINAL_GL(MultiDrawArraysIndirect);
		DECLARE_ORIGINAL_GL(MultiDrawArraysIndirectCount);

		DECLARE_ORIGINAL_GL(MultiDrawElements);
		DECLARE_ORIGINAL_GL(MultiDrawElementsIndirect);
		DECLARE_ORIGINAL_GL(MultiDrawElementsIndirectCount);
	}
}
}
}
}
}
}

#endif
