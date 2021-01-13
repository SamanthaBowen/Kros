#ifndef Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_TransformFeedbackTargetRef_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "TransformFeedback.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class TransformFeedbackLayer;

	class TransformFeedbackTarget
	{
		friend class OpenGl::TransformFeedbackLayer;

		public:
			GLenum Name;

			// TODO: GetCurrent
			void SetCurrent(TransformFeedback vertexArray);
		private:
			constexpr TransformFeedbackTarget(GLenum name) :
				Name(name)
			{
			}
	};
}
}
}
}

#endif
