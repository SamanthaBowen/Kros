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

#include "Framebuffer.hpp"
#include "FramebufferTarget.hpp"
#include "DrawFramebufferTarget.hpp"
#include "ReadFramebufferTarget.hpp"

#include "Renderbuffer.hpp"
#include "RenderbufferTarget.hpp"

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

			constexpr Renderbuffer GetRenderbuffer(GLuint id);
			void CreateRenderbuffers(GLsizei n, GLuint (&out)[]);
			void DeleteRenderbuffers(Utils::array_view<GLuint> renderbuffers);
			// TODO: IsValidRenderbuffer(GLuint id);

			RenderbufferTarget GetRenderbufferTarget(GLenum name);
			constexpr RenderbufferTarget GetRenderbufferTarget();

			Renderbuffer GetCurrentRenderbuffer();

			void Blit(GLint srcX0, GLint srcY0, GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1, GLbitfield mask, GLenum filter);
		private:
			Context *const mContext;
			GLuint mCurrentDrawFramebuffer;
			GLuint mCurrentReadFramebuffer;
			GLuint mCurrentRenderbuffer;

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

	constexpr Renderbuffer FramebufferLayer::GetRenderbuffer(GLuint id)
	{
		// TODO: Check?
		return Renderbuffer(id);
	}

	constexpr RenderbufferTarget FramebufferLayer::GetRenderbufferTarget()
	{
		return RenderbufferTarget(GL_RENDERBUFFER, GL_RENDERBUFFER_BINDING, &mCurrentRenderbuffer);
	}

	inline Renderbuffer FramebufferLayer::GetCurrentRenderbuffer()
	{
		return GetRenderbufferTarget().GetCurrent();
	}
}
}
}
}
}

#endif
