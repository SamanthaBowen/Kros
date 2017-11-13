#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTarget_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTarget_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "FramebufferTarget.hpp"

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

	class ReadFramebufferTarget :
		public FramebufferTarget
	{
		friend class detail::FramebufferLayer;

		public:
			void ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *data);
		private:
			constexpr ReadFramebufferTarget(GLuint *current) :
				FramebufferTarget(GL_READ_FRAMEBUFFER, GL_READ_FRAMEBUFFER_BINDING, current)
			{
			}
	};
}
}
}
}
}

#endif
