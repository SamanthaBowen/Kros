#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Synchronization_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Synchronization_hpp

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
		// General Synchronization
		DECLARE_ORIGINAL_GL(Finish);
		DECLARE_ORIGINAL_GL(Flush);

		// Sync Objects
		DECLARE_ORIGINAL_GL(ClientWaitSync);
		DECLARE_ORIGINAL_GL(DeleteSync);
		DECLARE_ORIGINAL_GL(FenceSync);
		DECLARE_ORIGINAL_GL(GetSynciv);
		DECLARE_ORIGINAL_GL(WaitSync);
	}
}
}
}
}
}
}

#endif
