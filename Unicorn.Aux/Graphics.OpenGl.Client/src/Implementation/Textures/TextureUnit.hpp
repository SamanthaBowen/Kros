#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_TextureUnit_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_TextureUnit_hpp

#include <string>
#include <vector>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "Sampler.hpp"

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

	class TextureUnit
	{
		friend class detail::TextureLayer;

		public:
			GLuint Id;
			GLenum Name;

			void SetCurrentSampler(Sampler sampler);
		private:
			constexpr TextureUnit(GLuint id, GLenum name) :
				Id(id),
				Name(name)
			{
			}
	};
}
}
}
}
}

#endif
