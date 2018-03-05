#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Query_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Query_hpp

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
		// Queries
		DECLARE_ORIGINAL_GL(BeginConditionalRender);
		DECLARE_ORIGINAL_GL(BeginQuery);
		DECLARE_ORIGINAL_GL(BeginQueryIndexed);
		DECLARE_ORIGINAL_GL(DeleteQueries);
		DECLARE_ORIGINAL_GL(EndConditionalRender);
		DECLARE_ORIGINAL_GL(EndQuery);
		DECLARE_ORIGINAL_GL(EndQueryIndexed);
		DECLARE_ORIGINAL_GL(GenQueries);
		DECLARE_ORIGINAL_GL(GetQueryiv);
		DECLARE_ORIGINAL_GL(GetQueryIndexediv);
		DECLARE_ORIGINAL_GL(GetQueryObjectiv);
		DECLARE_ORIGINAL_GL(GetQueryObjectuiv);
		DECLARE_ORIGINAL_GL(GetQueryObjecti64v);
		DECLARE_ORIGINAL_GL(GetQueryObjectui64v);
		DECLARE_ORIGINAL_GL(GetQueryBufferObjectiv);
		DECLARE_ORIGINAL_GL(GetQueryBufferObjectuiv);
		DECLARE_ORIGINAL_GL(GetQueryBufferObjecti64v);
		DECLARE_ORIGINAL_GL(GetQueryBufferObjectui64v);
		DECLARE_ORIGINAL_GL(IsQuery);
		DECLARE_ORIGINAL_GL(QueryCounter);
	}
}
}
}
}
}
}

#endif
