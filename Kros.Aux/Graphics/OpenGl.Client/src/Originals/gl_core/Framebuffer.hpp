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

#ifndef Kros_Aux_Graphics_OpenGl_detail_gl_core_Framebuffer_hpp
#define Kros_Aux_Graphics_OpenGl_detail_gl_core_Framebuffer_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
namespace detail
{
namespace Originals
{
	namespace gl_core
	{
		// General
		DECLARE_ORIGINAL_GL(BindFramebuffer);
		DECLARE_ORIGINAL_GL(BlitFramebuffer);
		DECLARE_ORIGINAL_GL(CheckFramebufferStatus);
		DECLARE_ORIGINAL_GL(DeleteFramebuffers);
		DECLARE_ORIGINAL_GL(DrawBuffer);
		DECLARE_ORIGINAL_GL(DrawBuffers);
		DECLARE_ORIGINAL_GL(FramebufferTexture);
		DECLARE_ORIGINAL_GL(FramebufferTexture1D);
		DECLARE_ORIGINAL_GL(FramebufferTexture2D);
		DECLARE_ORIGINAL_GL(FramebufferTexture3D);
		DECLARE_ORIGINAL_GL(FramebufferTextureLayer);
		DECLARE_ORIGINAL_GL(GenFramebuffers);
		DECLARE_ORIGINAL_GL(ReadBuffer);
		DECLARE_ORIGINAL_GL(ReadPixels);

		// Renderbuffers
		DECLARE_ORIGINAL_GL(GenRenderbuffers);
		DECLARE_ORIGINAL_GL(DeleteRenderbuffers);
		DECLARE_ORIGINAL_GL(BindRenderbuffer);
		DECLARE_ORIGINAL_GL(FramebufferRenderbuffer);

		// Whole Framebuffer
		DECLARE_ORIGINAL_GL(Clear);
		DECLARE_ORIGINAL_GL(ClearColor);
		DECLARE_ORIGINAL_GL(ClearDepth);
		DECLARE_ORIGINAL_GL(ClearDepthf);
		DECLARE_ORIGINAL_GL(ClearStencil);
		DECLARE_ORIGINAL_GL(ColorMask);
		DECLARE_ORIGINAL_GL(ColorMaski);
		DECLARE_ORIGINAL_GL(DepthMask);
		DECLARE_ORIGINAL_GL(StencilMask);
		DECLARE_ORIGINAL_GL(StencilMaskSeparate);
	}
}
}
}
}
}
}

#endif
