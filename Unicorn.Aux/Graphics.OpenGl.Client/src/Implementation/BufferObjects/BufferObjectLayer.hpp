#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_BufferObjectLayer_hpp

#include <memory>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "BufferObjectRef.hpp"
#include "BufferObjectTargetRef.hpp"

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
	class Context;
	class BufferObjectRef;

	class BufferObjectLayer
	{
		friend class detail::Context;

		public:
			constexpr BufferObjectRef GetBufferObject(GLuint id)
			{
				// TODO: Check if valid?
				return BufferObjectRef(id);
			}

			constexpr BufferObjectTargetRef GetBufferObjectTarget(GLenum id)
			{
				// TODO: Check if valid?
				return BufferObjectTargetRef(id);
			}

			void Create(GLsizei n, GLuint (&out)[]);
			void Delete(const GLuint (&bufferObjects)[], GLsizei bufferObjectsSize);
			// TODO: bool IsValidBufferObject(GLsizei id);
		private:
			BufferObjectLayer() = default;
	};
}
}
}
}
}

#endif
