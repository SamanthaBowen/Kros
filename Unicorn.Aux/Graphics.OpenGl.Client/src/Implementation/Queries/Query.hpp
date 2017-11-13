#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Query_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Query_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "../IdentifiedObject.hpp"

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

	class Query :
		public IdentifiedObject
	{
		friend class detail::QueryLayer;

		public:
			// TODO: BeginConditionalRender
			// TODO: EndConditionalRender
			// TODO: GetParameter
		private:
			constexpr Query(GLuint id) :
				IdentifiedObject(GL_QUERY, id)
			{
			}
	};
}
}
}
}
}

#endif
