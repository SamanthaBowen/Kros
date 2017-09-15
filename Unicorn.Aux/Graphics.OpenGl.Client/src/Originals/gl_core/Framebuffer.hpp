#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Framebuffer_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_Framebuffer_hpp

#define GL_GLEXT_PROTOTYPES

#include <type_traits>
#include <GL/glcorearb.h>

#include "Originals/Macros.hpp"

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
		DECLARE_ORIGINAL_GL(FramebufferTexture);
		DECLARE_ORIGINAL_GL(FramebufferTexture1D);
		DECLARE_ORIGINAL_GL(FramebufferTexture2D);
		DECLARE_ORIGINAL_GL(FramebufferTexture3D);
		DECLARE_ORIGINAL_GL(GenFramebuffers);
		DECLARE_ORIGINAL_GL(ReadBuffer);
		DECLARE_ORIGINAL_GL(ReadPixels);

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

		// TODO: Move to Post-Fragment
		DECLARE_ORIGINAL_GL(BlendEquationSeparate);
		DECLARE_ORIGINAL_GL(BlendEquationSeparatei);
		DECLARE_ORIGINAL_GL(BlendFunc);
		DECLARE_ORIGINAL_GL(BlendFunci);
		DECLARE_ORIGINAL_GL(BlendFuncSeparate);
		DECLARE_ORIGINAL_GL(BlendFuncSeparatei);
	}
}
}
}
}
}
}

#endif
