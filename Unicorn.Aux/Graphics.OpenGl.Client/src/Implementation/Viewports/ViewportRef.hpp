#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ViewportRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ViewportRef_hpp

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
	class ViewportLayer;

	class ViewportRef
	{
		friend class detail::ViewportLayer;

		public:
			const GLuint Id;

			// TODO: GetDimensions();
			void SetDimensions(GLfloat x, GLfloat y, GLfloat w, GLfloat h);
			void SetDimensions(const GLfloat (&dimensions)[4]);

			// TODO: GetDepthRange();
			void SetDepthRange(GLdouble nearVal, GLdouble farVal);

			void SetScissor(GLint left, GLint bottom, GLsizei width, GLsizei height);
			void SetScissor(const GLint (&scissor)[4]);
		private:
			// TODO: Viewport Data

			constexpr ViewportRef(GLuint id) :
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
