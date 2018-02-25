#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_BufferObject_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_BufferObject_hpp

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
		// Buffer Objects
		DECLARE_ORIGINAL_GL(BindBuffer);
		DECLARE_ORIGINAL_GL(BindBufferBase);
		DECLARE_ORIGINAL_GL(BindBufferRange);
		DECLARE_ORIGINAL_GL(BufferData);
		DECLARE_ORIGINAL_GL(BufferStorage);
		DECLARE_ORIGINAL_GL(BufferSubData);
		DECLARE_ORIGINAL_GL(CopyBufferSubData);
		DECLARE_ORIGINAL_GL(DeleteBuffers);
		DECLARE_ORIGINAL_GL(FlushMappedBufferRange);
		DECLARE_ORIGINAL_GL(GenBuffers);
		DECLARE_ORIGINAL_GL(GetBufferPointerv);
		DECLARE_ORIGINAL_GL(MapBuffer);
		DECLARE_ORIGINAL_GL(MapBufferRange);
		DECLARE_ORIGINAL_GL(UnmapBuffer);
	}
}
}
}
}
}
}

#endif
