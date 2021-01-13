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
	void glDrawArrays(GLenum mode, GLint first, GLsizei count)
	{
		GetContext()->DrawArrays(mode, first, count);
	}

	void glDrawArraysIndirect(GLenum mode, const void *indirect)
	{
		cerr << "glDrawArraysIndirect not supported." << endl;
		std::terminate();
	}

	void glDrawArraysInstanced(GLenum mode, GLint first, GLsizei count, GLsizei primcount)
	{
		glDrawArraysInstancedBaseInstance(mode, first, count, primcount, 0);
	}

	void glDrawArraysInstancedBaseInstance(GLenum mode, GLint first, GLsizei count, GLsizei primcount, GLuint baseinstance)
	{
		GetContext()->DrawArrayInstances(mode, first, count, baseinstance, primcount);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawArrays);
DEFINE_PROCEDURE(glDrawArraysIndirect);
DEFINE_PROCEDURE(glDrawArraysInstanced);
DEFINE_PROCEDURE(glDrawArraysInstancedBaseInstance);
