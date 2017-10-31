#include "OriginalGet.hpp"

#include "Originals/gl_core/Get.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;

void detail::OriginalGet(GLenum pname, GLboolean *params)
{
	Originals::gl_core::GetBooleanv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLdouble *params)
{
	Originals::gl_core::GetDoublev(pname, params);
}

void detail::OriginalGet(GLenum pname, GLfloat *params)
{
	Originals::gl_core::GetFloatv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLint *params)
{
	Originals::gl_core::GetIntegerv(pname, params);
}

void detail::OriginalGet(GLenum pname, GLuint *params)
{
	Originals::gl_core::GetIntegerv(pname, reinterpret_cast<GLint*>(params));
}

void detail::OriginalGet(GLenum pname, GLint64 *params)
{
	Originals::gl_core::GetInteger64v(pname, params);
}

void detail::OriginalGet(GLenum pname, GLvoid **params)
{
	Originals::gl_core::GetPointerv(pname, params);
}

void detail::OriginalGet(GLenum pname, const GLubyte **params)
{
	*params = Originals::gl_core::GetString(pname);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLboolean *params)
{
	Originals::gl_core::GetBooleani_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLdouble *params)
{
	Originals::gl_core::GetDoublei_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLfloat *params)
{
	Originals::gl_core::GetFloati_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLint *params)
{
	Originals::gl_core::GetIntegeri_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, GLint64 *params)
{
	Originals::gl_core::GetInteger64i_v(pname, index, params);
}

void detail::OriginalGet(GLenum pname, GLuint index, const GLubyte **params)
{
	*params = Originals::gl_core::GetStringi(pname, index);
}
