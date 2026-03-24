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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_FramebufferLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_FramebufferLayer_hpp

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

#include <Kros/Utils/array_view.hpp>

#include "Framebuffer.hpp"
#include "FramebufferTarget.hpp"
#include "DrawFramebufferTarget.hpp"
#include "ReadFramebufferTarget.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class FramebufferLayer
	{
		friend class OpenGl::Context;

		public:
			bool GetIsSrgbEnabled();
			void SetIsSrgbEnabled(bool enabled);

			void CreateFramebuffers(GLsizei n, GLuint (&out)[]);
			void DeleteFramebuffers(Utils::array_view<GLuint> framebuffers);
			constexpr Framebuffer GetFramebuffer(GLuint id);

			FramebufferTarget GetFramebufferTarget(GLenum name);
			constexpr DrawFramebufferTarget GetDrawFramebufferTarget();
			constexpr ReadFramebufferTarget GetReadFramebufferTarget();

			Framebuffer GetCurrentDrawFramebuffer();
			Framebuffer GetCurrentReadFramebuffer();

			void SetCurrentFramebuffer(Framebuffer framebuffer);

			void Blit(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
		private:
			Context *const mContext;
			GLuint mCurrentDrawFramebuffer;
			GLuint mCurrentReadFramebuffer;

			FramebufferLayer(Context *context);
	};

	constexpr Framebuffer FramebufferLayer::GetFramebuffer(GLuint id)
	{
		// TODO: Check?
		return Framebuffer(id);
	}

	constexpr DrawFramebufferTarget FramebufferLayer::GetDrawFramebufferTarget()
	{
		return DrawFramebufferTarget(&mCurrentDrawFramebuffer);
	}

	constexpr ReadFramebufferTarget FramebufferLayer::GetReadFramebufferTarget()
	{
		return ReadFramebufferTarget(&mCurrentReadFramebuffer);
	}

	inline Framebuffer FramebufferLayer::GetCurrentReadFramebuffer()
	{
		return GetReadFramebufferTarget().GetCurrent();
	}

	inline Framebuffer FramebufferLayer::GetCurrentDrawFramebuffer()
	{
		return GetDrawFramebufferTarget().GetCurrent();
	}
}
}
}
}

#endif
