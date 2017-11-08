#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
static inline auto &RefArray(T *array)
{
	return *(reinterpret_cast<T(*)[]>(array));
}

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	void glGetBooleanv(GLenum pname, GLboolean *params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	void glGetDoublev(GLenum pname, GLdouble *params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	void glGetFloatv(GLenum pname, GLfloat *params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	void glGetIntegerv(GLenum pname, GLint *params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	void glGetInteger64v(GLenum pname, GLint64 *params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	void glGetPointerv(GLenum pname, GLvoid **params)
	{
		GetContext()->Get(pname, RefArray(params));
	}

	const GLubyte *glGetString(GLenum name)
	{
		const GLubyte *str;

		GetContext()->Get(name, str);
		return str;
	}

	void glGetBooleani_v(GLenum pname, GLuint index, GLboolean *params)
	{
		GetContext()->Get(pname, index, RefArray(params));
	}

	void glGetDoublei_v(GLenum pname, GLuint index, GLdouble *params)
	{
		GetContext()->Get(pname, index, RefArray(params));
	}

	void glGetFloati_v(GLenum pname, GLuint index, GLfloat *params)
	{
		GetContext()->Get(pname, index, RefArray(params));
	}

	void glGetIntegeri_v(GLenum pname, GLuint index, GLint *params)
	{
		GetContext()->Get(pname, index, RefArray(params));
	}

	void glGetInteger64i_v(GLenum pname, GLuint index, GLint64 *params)
	{
		GetContext()->Get(pname, index, RefArray(params));
	}

	const GLubyte *glGetStringi(GLenum name, GLuint index)
	{
		const GLubyte *str;

		GetContext()->Get(name, index, str);
		return str;
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetBooleanv);
DEFINE_PROCEDURE(glGetDoublev);
DEFINE_PROCEDURE(glGetFloatv);
DEFINE_PROCEDURE(glGetIntegerv);
DEFINE_PROCEDURE(glGetInteger64v);
DEFINE_PROCEDURE(glGetPointerv);
DEFINE_PROCEDURE(glGetString);
DEFINE_PROCEDURE(glGetBooleani_v);
DEFINE_PROCEDURE(glGetDoublei_v);
DEFINE_PROCEDURE(glGetFloati_v);
DEFINE_PROCEDURE(glGetIntegeri_v);
DEFINE_PROCEDURE(glGetInteger64i_v);
DEFINE_PROCEDURE(glGetStringi);
