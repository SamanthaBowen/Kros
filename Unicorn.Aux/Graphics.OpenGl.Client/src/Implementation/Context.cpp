#include "Context.hpp"

#include <iostream>
#include <glm/gtc/matrix_transform.hpp>

#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

Context *Context::CurrentContext = nullptr;

void Context::OriginalGet(GLenum pname, GLboolean *params)
{
	Originals::gl_core::GetBooleanv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLdouble *params)
{
	Originals::gl_core::GetDoublev(pname, params);
}

void Context::OriginalGet(GLenum pname, GLfloat *params)
{
	Originals::gl_core::GetFloatv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLint *params)
{
	Originals::gl_core::GetIntegerv(pname, params);
}

void Context::OriginalGet(GLenum pname, GLuint *params)
{
	Originals::gl_core::GetIntegerv(pname, reinterpret_cast<GLint*>(params));
}

void Context::OriginalGet(GLenum pname, GLint64 *params)
{
	Originals::gl_core::GetInteger64v(pname, params);
}

void Context::OriginalGet(GLenum pname, GLvoid **params)
{
	Originals::gl_core::GetPointerv(pname, params);
}

void Context::OriginalGet(GLenum pname, const GLubyte **params)
{
	*params = Originals::gl_core::GetString(pname);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLboolean *params)
{
	Originals::gl_core::GetBooleani_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLdouble *params)
{
	Originals::gl_core::GetDoublei_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLfloat *params)
{
	Originals::gl_core::GetFloati_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLint *params)
{
	Originals::gl_core::GetIntegeri_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, GLint64 *params)
{
	Originals::gl_core::GetInteger64i_v(pname, index, params);
}

void Context::OriginalGet(GLenum pname, GLuint index, const GLubyte **params)
{
	*params = Originals::gl_core::GetStringi(pname, index);
}

Context::Context() :
	mShaderLayer(this),
	mCompatabilityLayer(this),
	mCurrentDrawFramebuffer(0),
	mCurrentReadFramebuffer(0)
{
}

void Context::PushError(GLenum error)
{
	mErrorStack.push(error);
}

GLenum Context::PeekError()
{
	auto error = PopError();
	PushError(error);
	return error;
}

GLenum Context::PopError()
{
	if (mErrorStack.size() > 0)
	{
		auto error = mErrorStack.top();
		mErrorStack.pop();
		return error;
	}
	else
		return Originals::gl_core::GetError();
}

GLuint Context::GetCurrentDrawFramebuffer()
{
	return mCurrentDrawFramebuffer;
}

void Context::SetCurrentDrawFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);

	mShaderLayer.UpdateReservedUniforms();
}

GLuint Context::GetCurrentReadFramebuffer()
{
	return mCurrentReadFramebuffer;
}

void Context::SetCurrentReadFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_READ_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);
}

void Context::SetCurrentFramebuffer(GLuint framebuffer)
{
	// TODO: Error Checking
	Originals::gl_core::BindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	OriginalGet(GL_DRAW_FRAMEBUFFER_BINDING, &mCurrentDrawFramebuffer);
	OriginalGet(GL_READ_FRAMEBUFFER_BINDING, &mCurrentReadFramebuffer);

	mShaderLayer.UpdateReservedUniforms();
}

ScreenBox Context::GetViewport()
{
	GLint box[4];

	OriginalGet(GL_VIEWPORT, &box[0]);
	return ScreenBox(box[0], box[1], box[2], box[3]);
}

void Context::SetViewport(GLint x, GLint y, GLsizei width, GLsizei height)
{
	Originals::gl_core::Viewport(x, y, width, height);
}

void Context::SetScissor(GLint x, GLint y, GLsizei width, GLsizei height)
{
	Originals::gl_core::Scissor(x, y, width, height);
}
