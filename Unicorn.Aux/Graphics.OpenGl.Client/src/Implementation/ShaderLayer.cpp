#include "ShaderLayer.hpp"

#include "Originals/gl_core.hpp"

using namespace std;
using namespace glm;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

ShaderLayer::ShaderLayer() :
	ReservedUniformLocationsCount(0)
{
}

GLuint ShaderLayer::GetReservedUniformLocation(GLuint internalId)
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return (max - 1) - internalId;
}

GLuint ShaderLayer::GetMaxUniformLocations() const
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return max - ReservedUniformLocationsCount;
}

GLuint ShaderLayer::GetMaxSubroutineUniformLocations() const
{
	GLuint max;

	Originals::gl_core::GetIntegerv(GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS, reinterpret_cast<GLint*>(&max));
	return max - ReservedUniformLocationsCount;
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, GLfloat value)
{
	Originals::gl_core::ProgramUniform1f(program, location, value);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, GLint value)
{
	Originals::gl_core::ProgramUniform1i(program, location, value);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, GLuint value)
{
	Originals::gl_core::ProgramUniform1ui(program, location, value);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const GLfloat *values, size_t count)
{
	Originals::gl_core::ProgramUniform1fv(program, location, count, values);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const GLint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1iv(program, location, count, values);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const GLuint *values, size_t count)
{
	Originals::gl_core::ProgramUniform1uiv(program, location, count, values);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2fv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2iv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLuint, 2> *values, size_t count)
{
	Originals::gl_core::ProgramUniform2uiv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3fv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3iv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLuint, 3> *values, size_t count)
{
	Originals::gl_core::ProgramUniform3uiv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLfloat, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4fv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4iv(program, location, count, &values[0][0]);
}

void ShaderLayer::SetProgramUniform(GLuint program, GLint location, const array<GLuint, 4> *values, size_t count)
{
	Originals::gl_core::ProgramUniform4uiv(program, location, count, &values[0][0]);
}
