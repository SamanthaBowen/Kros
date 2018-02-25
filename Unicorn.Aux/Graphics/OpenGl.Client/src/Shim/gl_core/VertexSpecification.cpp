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
	void glPrimitiveRestartIndex(GLuint index)
	{
		GetContext()->SetPrimitiveRestartIndex(index);
	}

	void glProvokingVertex(GLenum provokeMode)
	{
		GetContext()->SetProvokingVertexMode(provokeMode);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPrimitiveRestartIndex);
DEFINE_PROCEDURE(glProvokingVertex);
