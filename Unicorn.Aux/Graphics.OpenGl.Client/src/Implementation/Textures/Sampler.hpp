#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Sampler_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Sampler_hpp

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
	class TextureLayer;

	class Sampler
	{
		friend class detail::TextureLayer;

		public:
			const GLuint Id;

			void SetParameter(GLenum pname, GLfloat value);
			void SetParameter(GLenum pname, GLint value);
			// TODO: void SetParameter(GLenum pname, GLfloat (&value)[]);
			// TODO: void SetParameter(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLint (&value)[]);
			// TODO: void SetParameterInternal(GLenum pname, GLuint (&value)[]);
		private:
			constexpr Sampler(GLuint id) :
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
