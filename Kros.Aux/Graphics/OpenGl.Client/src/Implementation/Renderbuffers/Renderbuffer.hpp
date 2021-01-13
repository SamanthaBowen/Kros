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
	class RenderbufferLayer;
	class RenderbufferTarget;

	class Renderbuffer :
		public IdentifiedObject
	{
		friend class OpenGl::RenderbufferLayer;
		friend class OpenGl::RenderbufferTarget;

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

#endif
