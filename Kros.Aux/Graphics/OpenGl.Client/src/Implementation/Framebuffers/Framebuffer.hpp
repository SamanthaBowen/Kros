#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Framebuffer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_Framebuffer_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "../IdentifiedObject.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class FramebufferLayer;
	class FramebufferTarget;

	class Framebuffer :
		public IdentifiedObject
	{
		friend class OpenGl::FramebufferLayer;
		friend class OpenGl::FramebufferTarget;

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

#endif
