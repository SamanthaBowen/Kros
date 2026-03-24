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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_ViewportLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_ViewportLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "Viewport.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class ViewportLayer
	{
		friend class OpenGl::Context;

		// TODO: Doesn't glDepthRange need to be intercepted for Framebuffer 0?

		public:
			constexpr Viewport GetDefaultViewport()
			{
				return GetViewport(0);
			}

			constexpr Viewport GetViewport(GLuint id)
			{
				// TODO: Check if valid?
				return Viewport(id);
			}

			GLint GetMaxViewports();

			// TODO: GetClipControl;
			void SetClipControl(GLenum origin, GLenum depth);

			bool GetIsScissorTestEnabled();
			void SetIsScissorTestEnabled(bool enabled);
		private:
			constexpr ViewportLayer() = default;
	};
}
}
}
}

#endif
