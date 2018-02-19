#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline RasterizationLayer *GetRasterizationLayer()
{
	return Context::GetCurrent()->GetRasterizationLayer();
}

extern "C"
{
	void glCullFace(GLenum mode)
	{
		GetRasterizationLayer()->SetCullFaces(mode);
	}

	void glFrontFace(GLenum mode)
	{
		GetRasterizationLayer()->SetFrontFace(mode);
	}

	void glPointSize(GLfloat size)
	{
		GetRasterizationLayer()->SetPointSize(size);
	}

	void glPolygonMode(GLenum face, GLenum mode)
	{
		GetRasterizationLayer()->SetPolygonMode(face, mode);
	}

	void glPolygonOffset(GLfloat factor, GLfloat units)
	{
		GetRasterizationLayer()->SetPolygonOffset(factor, units);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCullFace);
DEFINE_PROCEDURE(glFrontFace);
DEFINE_PROCEDURE(glPointSize);
DEFINE_PROCEDURE(glPolygonMode);
DEFINE_PROCEDURE(glPolygonOffset);
