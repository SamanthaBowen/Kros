#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glMutliDrawElements(GLenum mode, const GLsizei *count, GLenum type, const GLvoid *const *indices, GLsizei drawcount)
	{
		cerr << "glMutliDrawElements not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsBaseVertex(GLenum mode, const GLsizei *count, GLenum type, const GLvoid *const *indices, GLsizei drawcount, const GLint *basevertex)
	{
		cerr << "glMultiDrawElementsBaseVertex not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsIndirect(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount, GLsizei stride)
	{
		cerr << "glMultiDrawElementsIndirect not supported." << endl;
		std::terminate();
	}

	void glMultiDrawElementsIndirectCount(GLenum mode, GLenum type, const void *indirect, GLintptr drawcount, GLsizei maxcount, GLsizei stride)
	{
		cerr << "glMultiDrawElementsIndirect not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glMutliDrawElements);
DEFINE_PROCEDURE(glMultiDrawElementsBaseVertex);
DEFINE_PROCEDURE(glMultiDrawElementsIndirect);
DEFINE_PROCEDURE(glMultiDrawElementsIndirectCount);
