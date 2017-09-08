#include "Context.hpp"

#include "Originals/gl_core.hpp"

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

Context *Context::CurrentContext = new Context();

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
