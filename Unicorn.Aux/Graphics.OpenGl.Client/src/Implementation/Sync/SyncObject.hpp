#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_SyncObject_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_SyncObject_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "../PointerObject.hpp"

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
	class SyncLayer;

	class SyncObject :
		public PointerObject<GLsync>
	{
		friend class detail::SyncLayer;

		public:
			void GetParameter(GLenum pname, GLsizei bufSize, GLsizei *length, GLint *values);

			void Wait(GLbitfield flags, GLuint64 timeoutNs);
			GLenum ClientWait(GLbitfield flags, GLuint64 timeoutNs);
		private:
			constexpr SyncObject(GLsync ptr) :
				PointerObject<GLsync>(ptr)
			{
			}
	};
}
}
}
}
}

#endif
