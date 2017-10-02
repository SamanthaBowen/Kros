#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_VertexArrayRef_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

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

	class VertexArrayRef
	{
		friend class detail::VertexArrayLayer;

		public:
			const GLuint Id;
		private:
			constexpr VertexArrayRef(GLuint id) :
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
