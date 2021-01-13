#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Get_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Get_hpp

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
		// Get
		DECLARE_ORIGINAL_GL(GetBooleanv);
		DECLARE_ORIGINAL_GL(GetDoublev);
		DECLARE_ORIGINAL_GL(GetFloatv);
		DECLARE_ORIGINAL_GL(GetIntegerv);
		DECLARE_ORIGINAL_GL(GetInteger64v);
		DECLARE_ORIGINAL_GL(GetPointerv);
		DECLARE_ORIGINAL_GL(GetString);
		DECLARE_ORIGINAL_GL(GetBooleani_v);
		DECLARE_ORIGINAL_GL(GetDoublei_v);
		DECLARE_ORIGINAL_GL(GetFloati_v);
		DECLARE_ORIGINAL_GL(GetIntegeri_v);
		DECLARE_ORIGINAL_GL(GetInteger64i_v);
		DECLARE_ORIGINAL_GL(GetStringi);
	}
}
}
}
}
}
}

#endif
