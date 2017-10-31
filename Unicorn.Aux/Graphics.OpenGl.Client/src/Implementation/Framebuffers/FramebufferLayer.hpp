#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferLayer_hpp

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

#include <Unicorn/Utils/array_view.hpp>

#include "FramebufferRef.hpp"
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
	class Context;

	class FramebufferLayer
	{
		friend class detail::Context;

		public:
			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> framebuffers);

			FramebufferTargetRef GetFramebufferTarget(GLuint id);

			constexpr FramebufferTargetRef GetDrawFramebufferTarget()
			{
				return FramebufferTargetRef(GL_DRAW_FRAMEBUFFER, GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);
			}

			constexpr FramebufferTargetRef GetReadFramebufferTarget()
			{
				return FramebufferTargetRef(GL_READ_FRAMEBUFFER, GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);
			}

			constexpr FramebufferRef GetFramebuffer(GLuint id)
			{
				// TODO: Check?
				return FramebufferRef(id);
			}

			FramebufferRef GetCurrentDrawFramebuffer();
			FramebufferRef GetCurrentReadFramebuffer();

			void SetCurrentFramebuffer(FramebufferRef framebuffer);

			void Blit(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
		private:
			Context *const mContext;
			GLuint mCurrentDrawFramebuffer;
			GLuint mCurrentReadFramebuffer;

			FramebufferLayer(Context *context);
	};

	inline FramebufferRef FramebufferLayer::GetCurrentReadFramebuffer()
	{
		return GetReadFramebufferTarget().GetCurrent();
	}

	inline FramebufferRef FramebufferLayer::GetCurrentDrawFramebuffer()
	{
		return GetDrawFramebufferTarget().GetCurrent();
	}
}
}
}
}
}

#endif
