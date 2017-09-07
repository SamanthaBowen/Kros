#include <iostream>

#include "Implementation/Context.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
using Array = T[];

template <typename T>
inline static Array<T> &RefArray(T *array)
{
	return *(reinterpret_cast<Array<T>*>(array));
}

extern "C"
{
	void glGetBooleanv(GLenum pname, GLboolean *params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	void glGetDoublev(GLenum pname, GLdouble *params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	void glGetFloatv(GLenum pname, GLfloat *params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	void glGetIntegerv(GLenum pname, GLint *params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	void glGetInteger64v(GLenum pname, GLint64 *params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	void glGetPointerv(GLenum pname, GLvoid **params)
	{
		Context::CurrentContext->Get(pname, RefArray(params));
	}

	const GLubyte *glGetString(GLenum name)
	{
		const GLubyte *str;

		Context::CurrentContext->Get(name, str);
		return str;
	}

	void glGetBooleani_v(GLenum pname, GLuint index, GLboolean *params)
	{
		Context::CurrentContext->Get(pname, index, RefArray(params));
	}

	void glGetDoublei_v(GLenum pname, GLuint index, GLdouble *params)
	{
		Context::CurrentContext->Get(pname, index, RefArray(params));
	}

	void glGetFloati_v(GLenum pname, GLuint index, GLfloat *params)
	{
		Context::CurrentContext->Get(pname, index, RefArray(params));
	}

	void glGetIntegeri_v(GLenum pname, GLuint index, GLint *params)
	{
		Context::CurrentContext->Get(pname, index, RefArray(params));
	}

	void glGetInteger64i_v(GLenum pname, GLuint index, GLint64 *params)
	{
		Context::CurrentContext->Get(pname, index, RefArray(params));
	}

	const GLubyte *glGetStringi(GLenum name, GLuint index)
	{
		const GLubyte *str;

		Context::CurrentContext->Get(name, index, str);
		return str;
	}
}
