#include <iostream>
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGetTexEnvfv(GLenum target, GLenum pname, GLfloat *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetTexEnvfv)>("glGetTexEnvfv");
		original(target, pname, params);
	}

	void glGetTexEnviv(GLenum target, GLenum pname, GLint *params)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGetTexEnviv)>("glGetTexEnviv");
		original(target, pname, params);
	}

	void glTexEnvf(GLenum target, GLenum pname, GLfloat param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexEnvf)>("glTexEnvf");
		original(target, pname, param);
	}

	void glTexEnvi(GLenum target, GLenum pname, GLint param)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glTexEnvi)>("glTexEnvi");
		original(target, pname, param);
	}
}
