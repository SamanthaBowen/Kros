#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ViewportLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ViewportLayer_hpp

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

namespace Unicorn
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
