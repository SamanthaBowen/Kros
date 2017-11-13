#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedback_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TransformFeedback_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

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

	class TransformFeedback
	{
		friend class detail::TransformFeedbackLayer;

		public:
			const GLuint Id;
		private:
			constexpr TransformFeedback(GLuint id) :
				Id(id)
			{
			}
	};
}
}
}
}
}

#endif
