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

#ifndef Kros_Aux_Graphics_OpenGl_Implementation_FramebufferTarget_hpp
#define Kros_Aux_Graphics_OpenGl_Implementation_FramebufferTarget_hpp

#ifndef GL_GLEXT_PROTOTYPES
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#undef GL_GLEXT_PROTOTYPES
#else
#include <GL/glcorearb.h>
#endif

#include <Kros/Utils/array_view.hpp>

#include "Framebuffer.hpp"
#include "../Renderbuffers/Renderbuffer.hpp"
#include "../Renderbuffers/RenderbufferTarget.hpp"
#include "../Textures/Texture.hpp"

namespace Kros
{
namespace Aux
{
namespace Graphics
{
namespace OpenGl
{
	class FramebufferLayer;

	class FramebufferTarget
	{
		friend class OpenGl::FramebufferLayer;

		public:
			const GLenum Name;

			Framebuffer GetCurrent();
			void SetCurrent(Framebuffer framebuffer);
			GLenum CheckStatus();
			void AttachTexture(GLenum attachment, Texture texture, GLint level);
			void AttachTexture1D(GLenum attachment, GLenum textarget, Texture texture, GLint level);
			void AttachTexture2D(GLenum attachment, GLenum textarget, Texture texture, GLint level);
			void AttachTexture3D(GLenum attachment, GLenum textarget, Texture texture, GLint level, GLint layer);
			void AttachTextureLayer(GLenum attachment, Texture texture, GLint level, GLint layer);
			void AttachRenderbuffer(GLenum attachment, RenderbufferTarget renderbufferTarget, Renderbuffer renderbuffer);
			void SetBuffers(GLenum mode);
		protected:
			constexpr FramebufferTarget(GLenum name, GLenum bindingName, GLuint *current) :
				Name(name),
				mBindingName(bindingName),
				mCurrent(current)
			{
			}
		private:
			GLenum mBindingName;
			GLuint *const mCurrent;

			constexpr FramebufferTarget(std::nullptr_t np) :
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

#endif
