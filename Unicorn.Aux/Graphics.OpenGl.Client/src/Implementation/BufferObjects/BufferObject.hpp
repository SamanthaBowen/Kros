#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObject_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObject_hpp

#include <string>
#include <vector>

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
	class BufferObjectLayer;
	class BufferObjectTarget;

	class BufferObject :
		public IdentifiedObject
	{
		friend class OpenGl::BufferObjectLayer;
		friend class OpenGl::BufferObjectTarget;

		private:
			constexpr BufferObject(GLuint id) :
				IdentifiedObject(GL_BUFFER, id)
			{
			}
	};
}
}
}
}

#endif
