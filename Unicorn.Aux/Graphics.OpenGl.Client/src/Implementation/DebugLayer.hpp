#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_DebugLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_DebugLayer_hpp

#include <memory>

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
	class Context;

	class DebugLayer
	{
		friend class Context;

		public:
			bool GetIsDebugOutputEnabled();
			void SetIsDebugOutputEnabled(bool enabled);

			void SetControl(GLenum source, GLenum type, GLenum severity, GLsizei count, const GLuint *ids, bool enabled);
			void SetCallback(GLDEBUGPROC callback, const void *userParam);
		private:
			DebugLayer() = default;
	};
}
}
}
}
}

#endif
