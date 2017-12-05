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
	void glDrawRangeElements(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const GLvoid *indices)
	{
		GetContext()->DrawRangeElements(mode, start, end, count, type, ptrdiff_t(indices));
	}

	void glDrawRangeElementsBaseVertex(GLenum mode, GLuint start, GLuint end, GLsizei count, GLenum type, const GLvoid *indices, GLint basevertex)
	{
		GetContext()->DrawRangeElements(mode, start, end, count, type, ptrdiff_t(indices), basevertex);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawRangeElements);
DEFINE_PROCEDURE(glDrawRangeElementsBaseVertex);
