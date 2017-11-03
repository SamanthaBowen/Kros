#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "TransformFeedbackRef.hpp"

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
	class TransformFeedbackLayer;

	class TransformFeedbackTargetRef
	{
		friend class detail::TransformFeedbackLayer;

		public:
			GLenum Name;

			// TODO: GetCurrent
			void SetCurrent(TransformFeedbackRef vertexArray);
		private:
			constexpr TransformFeedbackTargetRef(GLenum name) :
				Name(name)
			{
			}
	};
}
}
}
}
}

#endif
