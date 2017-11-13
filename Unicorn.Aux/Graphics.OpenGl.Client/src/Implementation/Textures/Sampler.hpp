#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Sampler_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Sampler_hpp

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
namespace detail
{
	class TextureLayer;

	class Sampler :
		public IdentifiedObject
	{
		friend class detail::TextureLayer;

		public:
			void SetParameter(GLenum pname, GLfloat value);
			void SetParameter(GLenum pname, GLint value);
			// TODO: void SetParameter(GLenum pname, GLfloat (&value)[]);
			// TODO: void SetParameter(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLuint (&value)[]);
		private:
			constexpr Sampler(GLuint id) :
				IdentifiedObject(GL_SAMPLER, id)
			{
			}
	};
}
}
}
}
}

#endif
