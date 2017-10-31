#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTargetRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTargetRef_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "FramebufferTargetRef.hpp"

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

	class ReadFramebufferTargetRef :
		public FramebufferTargetRef
	{
		friend class detail::FramebufferLayer;

		public:
			void ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *data);
		private:
			constexpr ReadFramebufferTargetRef(GLuint *current) :
				FramebufferTargetRef(GL_READ_FRAMEBUFFER, GL_READ_FRAMEBUFFER_BINDING, current)
			{
			}
	};
}
}
}
}
}

#endif
