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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_Viewport_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_Viewport_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class ViewportLayer;

	class Viewport
	{
		friend class OpenGl::ViewportLayer;

		public:
			const GLuint Id;

			// TODO: GetDimensions();
			void SetDimensions(GLfloat x, GLfloat y, GLfloat w, GLfloat h);
			void SetDimensions(const GLfloat (&dimensions)[4]);

			// TODO: GetDepthRange();
			void SetDepthRange(GLdouble nearVal, GLdouble farVal);

			bool GetIsScissorTestEnabled();
			void SetIsScissorTestEnabled(bool enabled);
			void SetScissor(GLint left, GLint bottom, GLsizei width, GLsizei height);
			void SetScissor(const GLint (&scissor)[4]);
		private:
			// TODO: Viewport Data

			constexpr Viewport(GLuint id) :
				Id(id)
			{
			}
	};
}
}
}
}

#endif
