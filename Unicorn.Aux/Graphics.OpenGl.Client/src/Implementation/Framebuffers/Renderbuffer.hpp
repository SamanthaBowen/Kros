#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Renderbuffer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Renderbuffer_hpp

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
	class RenderbufferTarget;

	class Renderbuffer :
		public IdentifiedObject
	{
		friend class detail::FramebufferLayer;
		friend class detail::RenderbufferTarget;

		private:
			constexpr Renderbuffer(GLenum id) :
				IdentifiedObject(GL_RENDERBUFFER, id)
			{
			}
	};
}
}
}
}
}

#endif
