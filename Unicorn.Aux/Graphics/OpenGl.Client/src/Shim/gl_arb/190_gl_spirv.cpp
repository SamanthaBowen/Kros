#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#include <GL/glcorearb.h>

using namespace std;

extern "C"
{
	void glSpecializeShaderARB
	(
		GLuint shader,
		const GLchar *pEntryPoint,
		GLuint numSpecializationConstants,
		const GLuint *pConstantIndex,
		const GLuint *pConstantValue
	)
	{
		glSpecializeShader(shader, pEntryPoint, numSpecializationConstants, pConstantIndex, pConstantValue);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glSpecializeShaderARB);
