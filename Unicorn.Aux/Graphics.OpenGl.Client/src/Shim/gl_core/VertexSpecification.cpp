#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glPrimitiveRestartIndex(GLuint index)
	{
		Originals::gl_core::PrimitiveRestartIndex(index);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPrimitiveRestartIndex);
