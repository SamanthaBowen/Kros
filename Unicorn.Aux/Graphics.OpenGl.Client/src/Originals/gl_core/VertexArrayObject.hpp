#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_VertexArrayObjects_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_VertexArrayObjects_hpp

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
		// Vertex Array Objects
		DECLARE_ORIGINAL_GL(BindVertexArray);
		DECLARE_ORIGINAL_GL(DeleteVertexArrays);
		DECLARE_ORIGINAL_GL(DisableVertexAttribArray);
		DECLARE_ORIGINAL_GL(EnableVertexAttribArray);
		DECLARE_ORIGINAL_GL(GenVertexArrays);
		DECLARE_ORIGINAL_GL(VertexAttribPointer);
		DECLARE_ORIGINAL_GL(VertexAttribIPointer);
		DECLARE_ORIGINAL_GL(VertexAttribLPointer);
	}
}
}
}
}
}
}

#endif
