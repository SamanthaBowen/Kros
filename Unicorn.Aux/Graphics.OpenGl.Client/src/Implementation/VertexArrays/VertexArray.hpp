#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArray_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArray_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <glm/glm.hpp>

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
	class VertexArrayLayer;

	/*
		Vao : class
			_.Attributes : list(AttributeArray)

		AttributeArray : class
			_.IsEnabled : mutable(bool)
			_.Start : union({ClientPointer : address}, {Buffer : BufferObject, Pointer : address})
			_.Stride : offset
			# ...
	*/

	class VertexArray :
		public IdentifiedObject
	{
		friend class detail::VertexArrayLayer;

		private:
			constexpr VertexArray(GLuint id) :
				IdentifiedObject(GL_VERTEX_ARRAY, id)
			{
			}
	};
}
}
}
}
}

#endif
