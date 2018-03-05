#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glMultiDrawArrays(GLenum mode, const GLint *first, const GLsizei *count, GLsizei drawcount)
	{
		cerr << "glMultiDrawArrays not supported." << endl;
		std::terminate();
	}

	void glMultiDrawArraysIndirect(GLenum mode, const void *indirect, GLsizei drawcount, GLsizei stride)
	{
		cerr << "glMultiDrawArraysIndirect not supported." << endl;
		std::terminate();
	}

	void glMultiDrawArraysIndirectCount(GLenum mode, const void *indirect, GLintptr drawcount, GLsizei maxdrawcount, GLsizei stride)
	{
		cerr << "glMultiDrawArraysIndirectCount not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glMultiDrawArrays);
DEFINE_PROCEDURE(glMultiDrawArraysIndirect);
DEFINE_PROCEDURE(glMultiDrawArraysIndirectCount);
