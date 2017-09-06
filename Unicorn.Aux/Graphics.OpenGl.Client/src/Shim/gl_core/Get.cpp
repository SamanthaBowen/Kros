#include <iostream>

#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGetBooleanv(GLenum pname, GLboolean *params)
	{
		cout << "Calling glGetBooleanv." << endl;

		switch (pname)
		{
			case GL_COLOR_MATRIX_STACK_DEPTH:
			case GL_MODELVIEW_STACK_DEPTH:
			case GL_PROJECTION_STACK_DEPTH:
			case GL_TEXTURE_STACK_DEPTH:
			case GL_MAX_COLOR_MATRIX_STACK_DEPTH:
			case GL_MAX_MODELVIEW_STACK_DEPTH:
			case GL_MAX_PROJECTION_STACK_DEPTH:
			case GL_MAX_TEXTURE_STACK_DEPTH:
			default:
				return Originals::gl_core::GetBooleanv(pname, params);
		}
	}

	void glGetDoublev(GLenum pname, GLdouble *params)
	{
		cout << "Calling glGetDoublev." << endl;
		return Originals::gl_core::GetDoublev(pname, params);
	}

	void glGetFloatv(GLenum pname, GLfloat *params)
	{
		cout << "Calling glGetFloatv." << endl;
		return Originals::gl_core::GetFloatv(pname, params);
	}

	void glGetIntegerv(GLenum pname, GLint *params)
	{
		cout << "Calling glGetIntegerv." << endl;
		return Originals::gl_core::GetIntegerv(pname, params);
	}

	void glGetInteger64v(GLenum pname, GLint64 *params)
	{
		cout << "Calling glGetInteger64v." << endl;
		return Originals::gl_core::GetInteger64v(pname, params);
	}

	const GLubyte *glGetString(GLenum name)
	{
		cout << "Calling glGetString." << endl;
		return Originals::gl_core::GetString(name);
	}

	void glGetBooleani_v(GLenum pname, GLuint index, GLboolean *params)
	{
		cout << "Calling glGetBooleani_v." << endl;
		Originals::gl_core::GetBooleani_v(pname, index, params);
	}

	void glGetDoublei_v(GLenum pname, GLuint index, GLdouble *params)
	{
		cout << "Calling glGetDoublei_v." << endl;
		Originals::gl_core::GetDoublei_v(pname, index, params);
	}

	void glGetFloati_v(GLenum pname, GLuint index, GLfloat *params)
	{
		cout << "Calling glGetFloati_v." << endl;
		Originals::gl_core::GetFloati_v(pname, index, params);
	}

	void glGetIntegeri_v(GLenum pname, GLuint index, GLint *params)
	{
		cout << "Calling glGetIntegeri_v." << endl;
		Originals::gl_core::GetIntegeri_v(pname, index, params);
	}

	void glGetInteger64i_v(GLenum pname, GLuint index, GLint64 *params)
	{
		cout << "Calling glGetInteger64i_v." << endl;
		Originals::gl_core::GetInteger64i_v(pname, index, params);
	}

	const GLubyte *glGetStringi(GLenum name, GLuint index)
	{
		cout << "Calling glGetStringi." << endl;
		return Originals::gl_core::GetStringi(name, index);
	}
}
