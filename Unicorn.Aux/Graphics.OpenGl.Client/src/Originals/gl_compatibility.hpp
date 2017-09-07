#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_compatibility
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_compatibility

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/gl.h>

#define DECLARE_ORIGINAL_GL(name) extern decltype(gl ## name) *const name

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
	namespace gl_compatibility
	{
		// Matrix
		DECLARE_ORIGINAL_GL(MatrixMode);
		DECLARE_ORIGINAL_GL(LoadMatrixd);
	}
}
}
}
}
}
}

#endif
