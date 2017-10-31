#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectRef_hpp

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
	class BufferObjectLayer;
	class BufferObjectTargetRef;

	class BufferObjectRef
	{
		friend class detail::BufferObjectLayer;
		friend class detail::BufferObjectTargetRef;

		public:
			const GLuint Id;
		private:
			constexpr BufferObjectRef(GLuint id) :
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
