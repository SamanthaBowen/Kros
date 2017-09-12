#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>
#include <glm/glm.hpp>

using namespace std;
using namespace glm;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T, size_t L>
using constarrayptr = const T(*)[L];

template <typename Matrix>
inline static const Matrix *MatrixArrayCast(const GLfloat *values)
{
	return reinterpret_cast<const Matrix *>(values);
}

inline static ProgramRef GetProgram(GLuint program)
{
	return Context::CurrentContext->GetShaderLayer()->GetProgram(program);
}

extern "C"
{
	void glProgramUniformMatrix2fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat2>(value), count, (transpose != GL_FALSE));
	}

	void glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat3>(value), count, (transpose != GL_FALSE));
	}

	void glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetProgram(program).SetUniform(location, MatrixArrayCast<mat4>(value), count, (transpose != GL_FALSE));
	}

	// TODO: Remaining glProgramUniformMatrix*
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glProgramUniformMatrix2fv);
DEFINE_PROCEDURE(glProgramUniformMatrix3fv);
DEFINE_PROCEDURE(glProgramUniformMatrix4fv);
