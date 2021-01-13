#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_QueryTarget_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_QueryTarget_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "Query.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class QueryLayer;

	class QueryTarget
	{
		friend class OpenGl::QueryLayer;

		public:
			GLenum Name;

			// TODO: void Begin(QueryRef query);
			// TODO: void Begin(GLuint index, QueryRef query);
			// TODO: void End();
			// TODO: void End(GLuint index);
			// TODO: void GetParameter(GLenum pname, GLint (&params)[]);
			// TODO: void GetParameter(GLuint index, GLenum pname, GLint (&params)[]);
			// TODO: void Counter(QueryRef query);
		private:
			constexpr QueryTarget(GLenum name) :
				Name(name)
			{
			}
	};
}
}
}
}

#endif
