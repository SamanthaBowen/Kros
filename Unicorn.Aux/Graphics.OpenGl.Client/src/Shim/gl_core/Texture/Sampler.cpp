#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core/Texture.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: glGenSamplers
	// TODO: glDeleteSamplers

	void glBindSampler(GLuint unit, GLuint sampler)
	{
		Originals::gl_core::BindSampler(unit, sampler);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindSampler);
