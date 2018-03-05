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
#include "../BufferObjects/BufferObject.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class QueryLayer;

	class Query :
		public IdentifiedObject
	{
		friend class OpenGl::QueryLayer;

		public:
			// TODO: BeginConditionalRender
			// TODO: EndConditionalRender

			// TODO: GetParameter (WATCH OUT, BEHAVIOR CHANGES BASED ON GL_QUERY_BUFFER BUFFER BINDING)
			void WriteParameterToBufferInt(BufferObject buffer, GLenum pname, GLintptr offset);
			void WriteParameterToBufferUint(BufferObject buffer, GLenum pname, GLintptr offset);
			void WriteParameterToBufferInt64(BufferObject buffer, GLenum pname, GLintptr offset);
			void WriteParameterToBufferUint64(BufferObject buffer, GLenum pname, GLintptr offset);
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

#endif
