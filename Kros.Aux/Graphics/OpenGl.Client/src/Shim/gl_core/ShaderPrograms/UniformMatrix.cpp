#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>
#include <glm/glm.hpp>

using namespace std;
using namespace glm;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T, size_t L>
using constarrayptr = const T(*)[L];

template <typename Matrix>
inline static const Matrix *MatrixArrayCast(const GLfloat *values)
{
	return reinterpret_cast<const Matrix *>(values);
}

inline static auto GetCurrentProgram()
{
	return Context::GetCurrent()->GetShaderLayer()->GetCurrentProgram();
}

extern "C"
{
	void glUniformMatrix2fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat2>(value), count, (transpose != GL_FALSE));
	}

	void glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat3>(value), count, (transpose != GL_FALSE));
	}

	void glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat *value)
	{
		GetCurrentProgram().SetUniform(location, MatrixArrayCast<mat4>(value), count, (transpose != GL_FALSE));
	}

	// TODO: Remaining glProgramUniformMatrix*
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glUniformMatrix2fv);
DEFINE_PROCEDURE(glUniformMatrix3fv);
DEFINE_PROCEDURE(glUniformMatrix4fv);
