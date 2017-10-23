#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_PostFragmentLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_PostFragmentLayer_hpp

#include <memory>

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
	class Context;

	class PostFragmentLayer
	{
		friend class Context;

		public:
			// TODO: std::array<GLfloat, 4> GetBlendColor();
			// TODO: void SetBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
			// TODO: SetBlendEquation(GLenum mode);
			// TODO: SetBlendEquation(GLuint buf, GLenum mode);
			// TODO: SetBlendEquation(GLenum modeRGB, GLenum modeAlpha);
			// TODO: SetBlendEquation(GLuint buf, GLenum modeRGB, GLenum modeAlpha);

			// TODO: property bool BlendEnabled { get; set; }
			// TODO: GetBlendSourceRgb, GetBlendSourceAlpha
			// TODO: GetBlendDestinationRgb, GetBlendDestinationAlpha
			// TODO: SetBlendFunction([GLuint buf], Glenum sfactor, GLenum dfactor);
			// TODO: SetBlendFunction([GLuint buf], Glenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha);

			GLenum GetDepthFunction() const;
			void SetDepthFunction(GLenum func);

			// TODO: property GLenum LogicOp { get; set; }

			// TODO: property GLfloat SampleCoverageValue { get; set; }
			// TODO: property GLboolean SampleCoverageInvert { get; set; }

			// TODO: SetSampleMask(GLuint maskNumber, GLbitfield mask);

			// TODO: Scissor stuff

			// TODO: property GLboolean IsStencilTestEnabled { get; set; }
			// TODO: Associated Stencil gets.
			void SetStencilFunction(GLenum face, GLenum func, GLint ref, GLuint mask);
			void SetStencilFunction(GLenum func, GLint ref, GLuint mask);
			void SetStencilOp(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass);
			void SetStencilOp(GLenum sfail, GLenum dpfail, GLenum dppass);
		private:
			PostFragmentLayer();
	};
}
}
}
}
}

#endif
