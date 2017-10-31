#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_Context_hpp

#include <stack>

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include <glm/glm.hpp>

#include "Convert.hpp"

#include "BufferObjects/BufferObjectLayer.hpp"
#include "Framebuffers/FramebufferLayer.hpp"
#include "Shaders/ShaderLayer.hpp"
#include "VertexArrays/VertexArrayLayer.hpp"
#include "Viewports/ViewportLayer.hpp"
#include "CompatibilityLayer.hpp"
#include "PostFragmentLayer.hpp"

#include "ScreenBox.hpp"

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
		friend class FramebufferLayer;
		friend class FramebufferTargetRef;
		friend class PostFragmentLayer;

		private:
			static void OriginalGet(GLenum pname, GLboolean *params);
			static void OriginalGet(GLenum pname, GLdouble *params);
			static void OriginalGet(GLenum pname, GLfloat *params);
			static void OriginalGet(GLenum pname, GLint *params);
			static void OriginalGet(GLenum pname, GLuint *params);
			static void OriginalGet(GLenum pname, GLint64 *params);
			static void OriginalGet(GLenum pname, GLvoid **params);
			static void OriginalGet(GLenum pname, const GLubyte **params);
			static void OriginalGet(GLenum pname, GLuint index, GLboolean *params);
			static void OriginalGet(GLenum pname, GLuint index, GLdouble *params);
			static void OriginalGet(GLenum pname, GLuint index, GLfloat *params);
			static void OriginalGet(GLenum pname, GLuint index, GLint *params);
			static void OriginalGet(GLenum pname, GLuint index, GLint64 *params);
			static void OriginalGet(GLenum pname, GLuint index, const GLubyte **params);

			template <typename T>
			static void OriginalGet(GLenum pname, T (*params)[])
			{
				OriginalGet(pname, reinterpret_cast<T*>(params));
			}

			template <typename T, size_t L>
			static void OriginalGet(GLenum pname, T (*params)[L])
			{
				OriginalGet(pname, reinterpret_cast<T*>(params));
			}

			template <typename T>
			static void OriginalGet(GLenum pname, GLuint index, T (*params)[])
			{
				OriginalGet(pname, index, reinterpret_cast<T*>(params));
			}

			template <typename T, size_t L>
			static void OriginalGet(GLenum pname, GLuint index, T (*params)[L])
			{
				OriginalGet(pname, index, reinterpret_cast<T*>(params));
			}

			BufferObjectLayer mBufferObjectLayer;
			FramebufferLayer mFramebufferLayer;
			ShaderLayer mShaderLayer;
			VertexArrayLayer mVertexArrayLayer;
			ViewportLayer mViewportLayer;
			PostFragmentLayer mPostFragmentLayer;
			CompatibilityLayer mCompatabilityLayer;
			std::stack<GLenum> mErrorStack;

			GLuint mCurrentDrawFramebuffer;
			GLuint mCurrentReadFramebuffer;
		public:
			static Context *CurrentContext;

			Context();

			inline BufferObjectLayer *GetBufferObjectLayer()
			{
				return &mBufferObjectLayer;
			}

			inline FramebufferLayer *GetFramebufferLayer()
			{
				return &mFramebufferLayer;
			}

			inline ShaderLayer *GetShaderLayer()
			{
				return &mShaderLayer;
			}

			inline VertexArrayLayer *GetVertexArrayLayer()
			{
				return &mVertexArrayLayer;
			}

			inline PostFragmentLayer *GetPostFragmentLayer()
			{
				return &mPostFragmentLayer;
			}

			inline ViewportLayer *GetViewportLayer()
			{
				return &mViewportLayer;
			}

			inline CompatibilityLayer *GetCompatabilityLayer()
			{
				return &mCompatabilityLayer;
			}

			void DrawArrays(GLenum mode, GLint first, GLuint count);
			// TODO: void DrawArrayInstances(GLmode mode, GLuint first, GLuint count, GLuint baseInstance, GLsizei instanceCount);
			void DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies);
			void DrawElements(GLenum mode, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex);
			// TODO: void DrawElementsIndirect(GLmode mode, GLtype, const void *indirect);
			// TODO: DrawElementInstances...
			void DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies);
			void DrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, ptrdiff_t indicies, GLint baseVertex);
			// TODO: DrawMultipleArrays...
			// TODO: DrawMultipleElements...
			// TODO: DrawTransformFeedback...

			template <typename T>
			void Get(GLenum pname, T &params);

			template <typename T>
			void Get(GLenum pname, GLuint index, T &params);

			bool GetIsEnabled(GLenum capability);
			bool GetIsEnabled(GLenum capability, GLuint index);
			void SetIsEnabled(GLenum capability, bool isEnabled);
			void SetIsEnabled(GLenum capability, GLuint index, bool isEnabled);

			void PushError(GLenum error);
			GLenum PeekError();
			GLenum PopError();
		private:
			template <typename T>
			void Draw(T &&drawCommand);
	};

	template <typename T>
	void Context::Get(GLenum pname, T &params)
	{
		switch (pname)
		{
			case GL_CURRENT_PROGRAM:
				Convert(mShaderLayer.GetCurrentProgram().Id, params);
				break;
			case GL_DRAW_FRAMEBUFFER_BINDING:
				Convert(mFramebufferLayer.GetDrawFramebufferTarget().GetCurrent().Id, params);
				break;
			case GL_READ_FRAMEBUFFER_BINDING:
				Convert(mFramebufferLayer.GetReadFramebufferTarget().GetCurrent().Id, params);
				break;
			case GL_DEPTH_FUNC:
				Convert(mPostFragmentLayer.GetDepthFunction(), params);
				break;
			case GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS:
				Convert(mShaderLayer.GetMaxSubroutineUniformLocations(), params);
				break;
			case GL_MAX_UNIFORM_LOCATIONS:
				Convert(mShaderLayer.GetMaxUniformLocations(), params);
				break;
			case GL_MATRIX_MODE:
				Convert(mCompatabilityLayer.GetCurrentMatrixMode(), params);
				break;
			case GL_COLOR_MATRIX:
				ConvertColorOrNormal(mCompatabilityLayer.GetColorMatrix(), params);
				break;
			case GL_MODELVIEW_MATRIX:
				Convert(mCompatabilityLayer.GetModelviewMatrix(), params);
				break;
			case GL_PROJECTION_MATRIX:
				Convert(mCompatabilityLayer.GetProjectionMatrix(), params);
				break;
			case GL_TEXTURE_MATRIX:
				Convert(mCompatabilityLayer.GetTextureMatrix(), params);
				break;
			case GL_COLOR_MATRIX_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetColorMatrixStackDepth(), params);
				break;
			case GL_MODELVIEW_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetModelviewMatrixStackDepth(), params);
				break;
			case GL_PROJECTION_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetProjectionMatrixStackDepth(), params);
				break;
			case GL_TEXTURE_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetTextureMatrixStackDepth(), params);
				break;
			case GL_MAX_COLOR_MATRIX_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetColorMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_MODELVIEW_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetModelviewMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_PROJECTION_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetProjectionMatrixStackMaxDepth(), params);
				break;
			case GL_MAX_TEXTURE_STACK_DEPTH:
				Convert(mCompatabilityLayer.GetTextureMatrixStackMaxDepth(), params);
				break;
			default:
				Context::OriginalGet(pname, &params);
				break;
		}
	}

	template <typename T>
	void Context::Get(GLenum pname, GLuint index, T &params)
	{
		switch (pname)
		{
			// TODO: Everything Implemented in Get(GLenum, T&).
			default:
				return OriginalGet(pname, index, &params);
		}
	}
}
}
}
}
}

#endif
