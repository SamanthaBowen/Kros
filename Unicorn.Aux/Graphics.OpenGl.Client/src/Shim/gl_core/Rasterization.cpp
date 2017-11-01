#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glCullFace(GLenum mode)
	{
		Context::CurrentContext->GetRasterizationLayer()->SetCullFaces(mode);
	}

	void glFrontFace(GLenum mode)
	{
		Context::CurrentContext->GetRasterizationLayer()->SetFrontFace(mode);
	}

	void glPolygonMode(GLenum face, GLenum mode)
	{
		Context::CurrentContext->GetRasterizationLayer()->SetPolygonMode(face, mode);
	}

	void glPolygonOffset(GLfloat factor, GLfloat units)
	{
		Context::CurrentContext->GetRasterizationLayer()->SetPolygonOffset(factor, units);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCullFace);
DEFINE_PROCEDURE(glFrontFace);
DEFINE_PROCEDURE(glPolygonMode);
DEFINE_PROCEDURE(glPolygonOffset);
