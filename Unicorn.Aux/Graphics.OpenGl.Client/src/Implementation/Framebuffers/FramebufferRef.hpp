#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferRef_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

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
	class FramebufferTargetRef;

	class FramebufferRef
	{
		friend class detail::FramebufferLayer;
		friend class detail::FramebufferTargetRef;

		public:
			const GLenum Id;
		private:
			constexpr FramebufferRef(GLenum id) :
				Id(id)
			{
			}
	};
}
}
}
}
}

#endif
