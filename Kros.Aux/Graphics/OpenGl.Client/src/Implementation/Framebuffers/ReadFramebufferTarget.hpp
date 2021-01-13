#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTarget_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_ReadFramebufferTarget_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "FramebufferTarget.hpp"
#include "../Textures/TextureTarget.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class FramebufferLayer;

	class ReadFramebufferTarget :
		public FramebufferTarget
	{
		friend class OpenGl::FramebufferLayer;

		public:
			void ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *data);

			void CopyToTextureImage1d(TextureTarget textureTarget, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLint border);
			void CopyToTextureImage2d(TextureTarget textureTarget, GLint level, GLenum internalFormat, GLint x, GLint y, GLsizei width, GLsizei height, GLint border);

			void CopyToTextureSubImage1d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint x, GLint y, GLsizei width);
			void CopyToTextureSubImage2d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint yOffset, GLint x, GLint y, GLsizei width, GLsizei height);
			void CopyToTextureSubImage3d(TextureTarget textureTarget, GLint level, GLint xOffset, GLint yOffset, GLint zOffset, GLint x, GLint y, GLsizei width, GLsizei height);
		private:
			constexpr ReadFramebufferTarget(GLuint *current) :
				FramebufferTarget(GL_READ_FRAMEBUFFER, GL_READ_FRAMEBUFFER_BINDING, current)
			{
			}
	};
}
}
}
}

#endif
