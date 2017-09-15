#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDrawElements(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices)
	{
		Originals::gl_core::DrawElements(mode, count, type, indices);
	}

	void glDrawElementsBaseVertex(GLenum mode, GLsizei count, GLenum type, const GLvoid *indices, GLint basevertex)
	{
		Originals::gl_core::DrawElementsBaseVertex(mode, count, type, indices, basevertex);
	}

	void glDrawArrays(GLenum mode, GLint first, GLsizei count)
	{
		Originals::gl_core::DrawArrays(mode, first, count);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawElements);
DEFINE_PROCEDURE(glDrawElementsBaseVertex);
DEFINE_PROCEDURE(glDrawArrays);
