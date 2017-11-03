#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_QueryRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_QueryRef_hpp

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
	class QueryLayer;

	class QueryRef
	{
		friend class detail::QueryLayer;

		public:
			const GLuint Id;

			// TODO: BeginConditionalRender
			// TODO: EndConditionalRender
			// TODO: GetParameter
		private:
			constexpr QueryRef(GLuint id) :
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
