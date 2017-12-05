#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_DrawFramebufferTarget_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_DrawFramebufferTarget_hpp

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
	class FramebufferLayer;

	class DrawFramebufferTarget :
		public FramebufferTarget
	{
		friend class OpenGl::FramebufferLayer;

		public:
			GLint GetMaxBufferCount();
			void SetBuffers(const Utils::array_view<GLenum> &buffers);

			void Clear(GLbitfield mask);

			// TODO: Get...
			void SetClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
			void SetClearDepth(GLdouble depth);
			void SetClearDepth(GLfloat depth);
			void SetClearStencil(GLint s);
			void SetColorMask(bool red, bool green, bool blue, bool alpha);
			void SetColorMask(GLuint buffer, bool red, bool green, bool blue, bool alpha);
			void SetDepthMask(bool depth);
			void SetStencilMask(GLuint mask);
			void SetStencilMask(GLenum face, GLuint mask);
		private:
			constexpr DrawFramebufferTarget(GLuint *current) :
				FramebufferTarget(GL_DRAW_FRAMEBUFFER, GL_DRAW_FRAMEBUFFER_BINDING, current)
			{
			}
	};
}
}
}
}

#endif
