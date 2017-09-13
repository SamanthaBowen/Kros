#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ScreenBox_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ScreenBox_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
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
	struct ScreenBox
	{
		GLint X;
		GLint Y;
		GLsizei Width;
		GLsizei Height;

		constexpr ScreenBox(GLint x, GLint y, GLsizei width, GLsizei height) :
			X(x), Y(y), Width(width), Height(height)
		{
		}

		constexpr GLdouble GetAspectRatio() const
		{
			return GLdouble(Width) / GLdouble(Height);
		}
	};
}
}
}
}
}

#endif
