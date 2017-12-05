#include <iostream>
#include <Unicorn/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

using namespace std;
using namespace Unicorn::Utils::Plusplus;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	void glGetBooleanv(GLenum pname, GLboolean *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetDoublev(GLenum pname, GLdouble *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetFloatv(GLenum pname, GLfloat *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetIntegerv(GLenum pname, GLint *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetInteger64v(GLenum pname, GLint64 *params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	void glGetPointerv(GLenum pname, GLvoid **params)
	{
		GetContext()->Get(pname, as_array(params));
	}

	const GLubyte *glGetString(GLenum name)
	{
		const GLubyte *str;

		GetContext()->Get(name, str);
		return str;
	}

	void glGetBooleani_v(GLenum pname, GLuint index, GLboolean *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetDoublei_v(GLenum pname, GLuint index, GLdouble *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetFloati_v(GLenum pname, GLuint index, GLfloat *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetIntegeri_v(GLenum pname, GLuint index, GLint *params)
	{
		GetContext()->Get(pname, index, as_array(params));
	}

	void glGetInteger64i_v(GLenum pname, GLuint index, GLint64 *params)
	{
		GetContext()->Get(pname, index, as_array(params));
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
