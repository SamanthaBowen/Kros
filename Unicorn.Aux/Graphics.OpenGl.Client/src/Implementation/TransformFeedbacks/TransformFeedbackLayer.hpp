#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedbackLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedbackLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Unicorn/Utils/array_view.hpp>

#include "TransformFeedbackRef.hpp"
#include "TransformFeedbackTargetRef.hpp"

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

	class TransformFeedbackLayer
	{
		friend class detail::Context;

		public:
			constexpr TransformFeedbackRef GetTransformFeedback(GLuint id)
			{
				// TODO: Check if valid?
				return TransformFeedbackRef(id);
			}

			constexpr TransformFeedbackTargetRef GetTransformFeedbackTarget(GLenum name)
			{
				// TODO: Check if valid?
				return TransformFeedbackTargetRef(name);
			}

			// TODO: constexpr MainTransformFeedbackTarget GetTransformFeedbackTarget();
			// TODO: BufferObjectTarget MainTransformFeedbackTarget.BufferTarget

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(Utils::array_view<GLuint> transformFeedbacks);
			// TODO: bool IsValidTransformFeedback(GLsizei id);

			void Begin(GLenum primitiveMode);
			void End();
			void Pause();
			void Resume();
		private:
			TransformFeedbackLayer() = default;
	};
}
}
}
}
}

#endif
