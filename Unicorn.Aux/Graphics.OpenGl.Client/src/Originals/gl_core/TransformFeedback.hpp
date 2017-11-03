#ifndef Unicorn_Aux_Graphics_OpenGl_detail_gl_core_TransformFeedback_hpp
#define Unicorn_Aux_Graphics_OpenGl_detail_gl_core_TransformFeedback_hpp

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
		// Transform Feedbacks
		DECLARE_ORIGINAL_GL(BeginTransformFeedback);
		DECLARE_ORIGINAL_GL(BindTransformFeedback);
		DECLARE_ORIGINAL_GL(DeleteTransformFeedbacks);
		DECLARE_ORIGINAL_GL(EndTransformFeedback);
		DECLARE_ORIGINAL_GL(GenTransformFeedbacks);
		DECLARE_ORIGINAL_GL(IsTransformFeedback);
		DECLARE_ORIGINAL_GL(PauseTransformFeedback);
		DECLARE_ORIGINAL_GL(ResumeTransformFeedback);
	}
}
}
}
}
}
}

#endif
