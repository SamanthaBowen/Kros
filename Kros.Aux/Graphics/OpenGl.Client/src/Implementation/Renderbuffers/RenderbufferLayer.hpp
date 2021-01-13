#ifndef Kros_Aux_Graphics_OpenGl_Implementation_RenderbufferLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_RenderbufferLayer_hpp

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

#include "Renderbuffer.hpp"
#include "RenderbufferTarget.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class RenderbufferLayer
	{
		friend class OpenGl::Context;

		public:
			constexpr Renderbuffer GetRenderbuffer(GLuint id);
			void CreateRenderbuffers(GLsizei n, GLuint (&out)[]);
			void DeleteRenderbuffers(Utils::array_view<GLuint> renderbuffers);
			// TODO: IsValidRenderbuffer(GLuint id);

			RenderbufferTarget GetRenderbufferTarget(GLenum name);
			constexpr RenderbufferTarget GetRenderbufferTarget();

			Renderbuffer GetCurrentRenderbuffer();
		private:
			Context *const mContext;
			GLuint mCurrentRenderbuffer;

			RenderbufferLayer(Context *context);
	};

	constexpr Renderbuffer RenderbufferLayer::GetRenderbuffer(GLuint id)
	{
		// TODO: Check?
		return Renderbuffer(id);
	}

	constexpr RenderbufferTarget RenderbufferLayer::GetRenderbufferTarget()
	{
		return RenderbufferTarget(GL_RENDERBUFFER, GL_RENDERBUFFER_BINDING, &mCurrentRenderbuffer);
	}

	inline Renderbuffer RenderbufferLayer::GetCurrentRenderbuffer()
	{
		return GetRenderbufferTarget().GetCurrent();
	}
}
}
}
}

#endif
