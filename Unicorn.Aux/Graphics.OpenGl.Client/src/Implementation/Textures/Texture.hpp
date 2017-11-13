#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Texture_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Texture_hpp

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
	class TextureTarget;

	class Texture :
		public IdentifiedObject
	{
		friend class detail::TextureLayer;
		friend class detail::TextureTarget;

		private:
			TextureLayer *const mLayer;
		public:
			// TODO: TextureTargetName GetType();

			/* TODO:
				ClearImage
				ClearSubImage
			*/
		private:
			constexpr Texture(TextureLayer *layer, GLuint id) :
				IdentifiedObject(GL_TEXTURE, id),
				mLayer(layer)
			{
			}
	};
}
}
}
}
}

#endif
