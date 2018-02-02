#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Label_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Label_hpp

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
		// Labels
		DECLARE_ORIGINAL_GL(ObjectLabel);
		DECLARE_ORIGINAL_GL(ObjectPtrLabel);
		DECLARE_ORIGINAL_GL(GetObjectLabel);
		DECLARE_ORIGINAL_GL(GetObjectPtrLabel);
	}
}
}
}
}
}
}

#endif
