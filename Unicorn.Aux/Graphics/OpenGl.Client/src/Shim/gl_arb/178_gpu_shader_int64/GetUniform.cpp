#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline ShaderLayer *GetShaderLayer()
{
	return Context::GetCurrent()->GetShaderLayer();
}

static inline auto GetProgram(GLuint program)
{
	return GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glGetUniformi64vARB(GLuint program, GLint location, GLint64 *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetUniformui64vARB(GLuint program, GLint location, GLuint64 *params)
	{
		GetProgram(program).GetUniform(location, params);
	}

	void glGetnUniformi64vARB(GLuint program, GLint location, GLsizei bufSize, GLint64 *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}

	void glGetnUniformui64vARB(GLuint program, GLint location, GLsizei bufSize, GLuint64 *params)
	{
		GetProgram(program).GetUniform(location, bufSize, params);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetUniformi64vARB);
DEFINE_PROCEDURE(glGetUniformui64vARB);
DEFINE_PROCEDURE(glGetnUniformi64vARB);
DEFINE_PROCEDURE(glGetnUniformui64vARB);
