#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Enable_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Enable_hpp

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
		// Enable
		DECLARE_ORIGINAL_GL(Disable);
		DECLARE_ORIGINAL_GL(Disablei);
		DECLARE_ORIGINAL_GL(Enable);
		DECLARE_ORIGINAL_GL(Enablei);
		DECLARE_ORIGINAL_GL(IsEnabled);
		DECLARE_ORIGINAL_GL(IsEnabledi);
	}
}
}
}
}
}
}

#endif
