#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp

#include <GL/gl.h>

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
	class Context
	{
		private:
			void OriginalGet(GLenum pname, GLboolean *params)
			{

			}
		public:
			template <typename T>
			void Get(GLenum pname, T *params)
			{
				switch (pname)
				{
					case GL_COLOR_MATRIX_STACK_DEPTH:
					case GL_MODELVIEW_STACK_DEPTH:
					case GL_PROJECTION_STACK_DEPTH:
					case GL_TEXTURE_STACK_DEPTH:
					case GL_MAX_COLOR_MATRIX_STACK_DEPTH:
					case GL_MAX_MODELVIEW_STACK_DEPTH:
					case GL_MAX_PROJECTION_STACK_DEPTH:
					case GL_MAX_TEXTURE_STACK_DEPTH:
					default:
						return original(pname, params);
				}
			}
	};
}
}
}
}
}

#endif
