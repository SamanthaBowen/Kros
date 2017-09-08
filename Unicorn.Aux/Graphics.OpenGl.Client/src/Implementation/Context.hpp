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
#include "CompatibilityLayer.hpp"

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
			static void OriginalGet(GLenum pname, GLboolean *params);
			static void OriginalGet(GLenum pname, GLdouble *params);
			static void OriginalGet(GLenum pname, GLfloat *params);
			static void OriginalGet(GLenum pname, GLint *params);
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

			template <typename T>
			static void OriginalGet(GLenum pname, GLuint index, T (*params)[])
			{
				OriginalGet(pname, index, reinterpret_cast<T*>(params));
			}

			CompatibilityLayer mCompatabilityLayer;
			std::stack<GLenum> mErrorStack;

			void PushError(GLenum error);
		public:
			static Context *CurrentContext;

			inline CompatibilityLayer *GetCompatabilityLayer()
			{
				return &mCompatabilityLayer;
			}

			GLenum PeekError();
			GLenum PopError();

			template <typename T>
			void Get(GLenum pname, T &params)
			{
				switch (pname)
				{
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
						OriginalGet(pname, &params);
						break;
				}
			}

			template <typename T>
			void Get(GLenum pname, GLuint index, T &params)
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
						return OriginalGet(pname, index, &params);
				}
			}
	};
}
}
}
}
}

#endif
