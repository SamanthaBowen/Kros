/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_DrawFramebufferTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_DrawFramebufferTarget_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "FramebufferTarget.hpp"

namespace Kros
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
