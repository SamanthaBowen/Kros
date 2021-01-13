#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices)
	{
		GetContext()->DrawElements(mode, count, type, ptrdiff_t(indices));
	}

	void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices, GLint basevertex)
	{
		GetContext()->DrawElements(mode, count, type, ptrdiff_t(indices), basevertex);
	}

	void glDrawElementsIndirect(GLenum mode, GLenum type, const void *indirect)
	{
		cerr << "glDrawElementsIndirect not supported." << endl;
		std::terminate();
	}

	void glDrawElementsInstanced(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount)
	{
		glDrawElementsInstancedBaseInstance(mode, count, type, indices, primcount, 0);
	}

	void glDrawElementsInstancedBaseInstance(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount, GLuint baseinstance)
	{
		cerr << "glDrawElementsInstancedBaseInstance not supported." << endl;
		std::terminate();
	}

	void glDrawElementsInstancedBaseVertex(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices, GLsizei primcount, GLint basevertex)
	{
		glDrawElementsInstancedBaseVertexBaseInstance(mode, count, type, indices, primcount, basevertex, 0);
	}

	void glDrawElementsInstancedBaseVertexBaseInstance(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices, GLsizei primcount, GLint basevertex, GLuint baseinstance)
	{
		cerr << "glDrawElementsInstancedBaseVertexBaseInstance not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawElements);
DEFINE_PROCEDURE(glDrawElementsBaseVertex);
DEFINE_PROCEDURE(glDrawElementsIndirect);
DEFINE_PROCEDURE(glDrawElementsInstanced);
DEFINE_PROCEDURE(glDrawElementsInstancedBaseInstance);
DEFINE_PROCEDURE(glDrawElementsInstancedBaseVertex);
DEFINE_PROCEDURE(glDrawElementsInstancedBaseVertexBaseInstance);
