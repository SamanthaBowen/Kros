#ifndef Unicorn_Aux_Graphics_OpenGl_Implementation_RenderbufferTarget_hpp
#define Unicorn_Aux_Graphics_OpenGl_Implementation_RenderbufferTarget_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include "Renderbuffer.hpp"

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

	class RenderbufferTarget
	{
		friend class detail::FramebufferLayer;

		public:
			const GLenum Name;

			Renderbuffer GetCurrent();
			void SetCurrent(Renderbuffer renderbuffer);

			// TODO: GetParameter, Storage, StorageMultisample
		protected:
			constexpr RenderbufferTarget(GLenum name, GLenum bindingName, GLuint *current) :
				Name(name),
				mBindingName(bindingName),
				mCurrent(current)
			{
			}
		private:
			GLenum mBindingName;
			GLuint *const mCurrent;

			constexpr RenderbufferTarget(std::nullptr_t np) :
				Name(0),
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
