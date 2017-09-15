#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_CompatibilityLayer_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_CompatibilityLayer_hpp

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

	class CompatibilityLayer
	{
		friend class Context;

		public:
			void SetPreProjectionTransform(const glm::dmat4 &preProjectionTransform);
			void SetPostProjectionTransform(const glm::dmat4 &postProjectionTransform);

			GLenum GetCurrentMatrixMode() const;
			void SetCurrentMatrixMode(GLenum matrixMode);

			glm::dmat4 GetColorMatrix() const;
			size_t GetColorMatrixStackDepth() const;
			size_t GetColorMatrixStackMaxDepth() const;

			glm::dmat4 GetModelviewMatrix() const;
			size_t GetModelviewMatrixStackDepth() const;
			size_t GetModelviewMatrixStackMaxDepth() const;

			glm::dmat4 GetProjectionMatrix() const;
			size_t GetProjectionMatrixStackDepth() const;
			size_t GetProjectionMatrixStackMaxDepth() const;

			glm::dmat4 GetTextureMatrix() const;
			size_t GetTextureMatrixStackDepth() const;
			size_t GetTextureMatrixStackMaxDepth() const;

			glm::dmat4 GetCurrentMatrix();
			void SetCurrentMatrix(const glm::dmat4 &matrix);
			void PushCurrentMatrix();
			void PopCurrentMatrix();
		private:
			using MatrixStack = std::stack<glm::dmat4>;

			static glm::dmat4 GetMatrix(const MatrixStack &matrixStack);
			static size_t GetMatrixStackDepth(const MatrixStack &matrixStack);

			Context *const mContext;

			glm::dmat4 mPreProjectionTransform;
			glm::dmat4 mPostProjectionTransform;

			GLenum mMatrixMode;
			MatrixStack mColorMStack;
			MatrixStack mModelviewMStack;
			MatrixStack mProjectionMStack;
			MatrixStack mTextureMStack;

			CompatibilityLayer(Context *context);

			MatrixStack &GetCurrentMatrixStack();
			void UpdateCurrentMatrixStack();
	};
}
}
}
}
}

#endif
