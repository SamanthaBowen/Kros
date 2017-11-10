#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferTargetRef_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_FramebufferTargetRef_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#include <GL/gl.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#include <GL/gl.h>
#endif

#include "FramebufferRef.hpp"
#include "../Textures/Texture.hpp"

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
	class FramebufferLayer;

	class FramebufferTargetRef
	{
		friend class detail::FramebufferLayer;

		public:
			const GLenum Id;

			// TODO: TextureRef

			FramebufferRef GetCurrent();
			void SetCurrent(FramebufferRef framebuffer);
			GLenum CheckStatus();
			void AttachTexture(GLenum attachment, Texture texture, GLint level);
			void AttachTexture1D(GLenum attachment, GLenum textarget, Texture texture, GLint level);
			void AttachTexture2D(GLenum attachment, GLenum textarget, Texture texture, GLint level);
			void AttachTexture3D(GLenum attachment, GLenum textarget, Texture texture, GLint level, GLint layer);
			void AttachTextureLayer(GLenum attachment, Texture texture, GLint level, GLint layer);
			void SetBuffers(GLenum mode);
		protected:
			constexpr FramebufferTargetRef(GLenum id, GLenum bindingName, GLuint *current) :
				Id(id),
				mBindingName(bindingName),
				mCurrent(current)
			{
			}
		private:
			GLenum mBindingName;
			GLuint *const mCurrent;

			constexpr FramebufferTargetRef(std::nullptr_t np) :
				Id(0),
				mBindingName(0),
				mCurrent(np)
			{
			}
	};
}
}
}
}
}

#endif
