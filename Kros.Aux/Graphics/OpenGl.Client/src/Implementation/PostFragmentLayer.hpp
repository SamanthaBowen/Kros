/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_PostFragmentLayer_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_PostFragmentLayer_hpp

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

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class Context;

	class PostFragmentLayer
	{
		friend class Context;

		public:
			bool GetIsBlendEnabled();
			bool GetIsBufferBlendEnabled(GLuint buf);
			void SetIsBlendEnabled(bool enabled);
			void SetIsBufferBlendEnabled(GLuint buf, bool enabled);

			// TODO: std::array<GLfloat, 4> GetBlendColor();
			void SetBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
			void SetBlendEquation(GLenum mode);
			void SetBufferBlendEquation(GLuint buf, GLenum mode);
			void SetBlendEquation(GLenum modeRGB, GLenum modeAlpha);
			void SetBufferBlendEquation(GLuint buf, GLenum modeRGB, GLenum modeAlpha);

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

			bool GetIsDitheringEnabled();
			void SetIsDitheringEnabled(bool enabled);

			bool GetIsLogicOpEnabled();
			void SetIsLogicOpEnabled(bool enabled);

			// TODO: GLenum GetLogicOp() const;
			void SetLogicOp(GLenum logicOp);

			bool GetIsMutlisamplingEnabled();
			void SetIsMultisamplingEnabled(bool enabled);

			bool GetIsSampleCoverageEnabled();
			void SetIsSampleCoverageEnabled(bool enabled);

			bool GetIsSampleAlphaToCoverageEnabled();
			void SetIsSampleAlphaToCoverageEnabled(bool enabled);

			// TODO: property GLfloat SampleCoverageValue { get; set; }
			// TODO: property GLboolean SampleCoverageInvert { get; set; }

			bool GetIsSampleMaskEnabled();
			void SetIsSampleMaskEnabled(bool enabled);

			// TODO: SetSampleMask(GLuint maskNumber, GLbitfield mask);

			// TODO: Scissor stuff

			bool GetIsStencilTestEnabled();
			void SetIsStencilTestEnabled(bool enabled);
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

#endif
