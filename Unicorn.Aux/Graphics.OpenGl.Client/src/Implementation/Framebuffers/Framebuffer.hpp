#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Framebuffer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Framebuffer_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "../IdentifiedObject.hpp"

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
	class FramebufferLayer;
	class FramebufferTarget;

	class Framebuffer :
		public IdentifiedObject
	{
		friend class detail::FramebufferLayer;
		friend class detail::FramebufferTarget;

		private:
			constexpr Framebuffer(GLenum id) :
				IdentifiedObject(GL_FRAMEBUFFER, id)
			{
			}
	};
}
}
}
}
}

#endif
