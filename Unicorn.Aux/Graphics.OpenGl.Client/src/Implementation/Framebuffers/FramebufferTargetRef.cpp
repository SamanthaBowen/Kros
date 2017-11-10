#include "FramebufferTargetRef.hpp"

#include <cassert>
#include <iostream>

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Framebuffer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

FramebufferRef FramebufferTargetRef::GetCurrent()
{
	if (mCurrent)
		return FramebufferRef(*mCurrent);
	else
	{
		GLuint framebuffer;
		OriginalGet(mBindingName, &framebuffer);
		return FramebufferRef(framebuffer);
	}
}

void FramebufferTargetRef::SetCurrent(FramebufferRef framebuffer)
{
	Originals::gl_core::BindFramebuffer(Id, framebuffer.Id);

	if (mCurrent)
		OriginalGet(mBindingName, mCurrent);
}

GLenum FramebufferTargetRef::CheckStatus()
{
	return Originals::gl_core::CheckFramebufferStatus(Id);
}

void FramebufferTargetRef::AttachTexture(GLenum attachment, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture(Id, attachment, texture.Id, level);
}

void FramebufferTargetRef::AttachTexture1D(GLenum attachment, GLenum textarget, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture1D(Id, attachment, textarget, texture.Id, level);
}

void FramebufferTargetRef::AttachTexture2D(GLenum attachment, GLenum textarget, Texture texture, GLint level)
{
	Originals::gl_core::FramebufferTexture2D(Id, attachment, textarget, texture.Id, level);
}

void FramebufferTargetRef::AttachTexture3D(GLenum attachment, GLenum textarget, Texture texture, GLint level, GLint layer)
{
	Originals::gl_core::FramebufferTexture3D(Id, attachment, textarget, texture.Id, level, layer);
}

void FramebufferTargetRef::AttachTextureLayer(GLenum attachment, Texture texture, GLint level, GLint layer)
{
	Originals::gl_core::FramebufferTextureLayer(Id, attachment, texture.Id, level, layer);
}

void FramebufferTargetRef::SetBuffers(GLenum mode)
{
	switch (Id)
	{
		case GL_DRAW_FRAMEBUFFER:
			Originals::gl_core::DrawBuffer(mode);
			break;
		case GL_READ_FRAMEBUFFER:
			Originals::gl_core::ReadBuffer(mode);
			break;
		default:
			// TODO: Error
			break;
	}
}
