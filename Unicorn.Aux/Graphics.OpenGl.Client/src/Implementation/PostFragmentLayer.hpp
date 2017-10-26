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
			void SetBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
			void SetBlendEquation(GLenum mode);
			void SetBufferBlendEquation(GLuint buf, GLenum mode);
			void SetBlendEquation(GLenum modeRGB, GLenum modeAlpha);
			void SetBufferBlendEquation(GLuint buf, GLenum modeRGB, GLenum modeAlpha);

			// TODO: property bool BlendEnabled { get; set; }
			// TODO: GetBlendSourceRgb, GetBlendSourceAlpha
			// TODO: GetBlendDestinationRgb, GetBlendDestinationAlpha
			void SetBlendFunction(GLenum sfactor, GLenum dfactor);
			void SetBufferBlendFunction(GLuint buf, GLenum sfactor, GLenum dfactor);
			void SetBlendFunction(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha);
			void SetBufferBlendFunction(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha);

			bool GetIsDepthTestEnabled() const;
			void SetIsDepthTestEnabled(bool isEnabled);

			GLenum GetDepthFunction() const;
			void SetDepthFunction(GLenum func);

			// TODO: GLenum GetLogicOp() const;
			void SetLogicOp(GLenum logicOp);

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
