#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_IdentifiedObject_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_IdentifiedObject_hpp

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

	class IdentifiedObject
	{
		friend class detail::Context;

		public:
			GLenum Namespace;
			GLuint Id;

			void GetLabel(GLsizei bufSize, GLsizei *length, char *label);
			void SetLabel(GLsizei length, const char *label);
		protected:
			constexpr IdentifiedObject(GLenum namespace_, GLuint id) :
				Namespace(namespace_),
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
