#include "ShaderRef.hpp"

#include <iostream>
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ShaderRef::GetParameter(GLenum pname, GLint &param)
{
	switch (pname)
	{
		case GL_SHADER_SOURCE_LENGTH:
			param = GetSourceLength();
			break;
		case GL_SHADER_TYPE:
			param = GetShaderType();
			break;
		default:
			Originals::gl_core::GetShaderiv(mId, pname, &param);
			break;
	}
}

void ShaderRef::GetParameter(GLenum pname, GLint (&param)[])
{
	switch (pname)
	{
		case GL_SHADER_SOURCE_LENGTH:
		case GL_SHADER_TYPE:
			GetParameter(pname, param[0]);
			break;
		default:
			Originals::gl_core::GetShaderiv(mId, pname, &param[0]);
			break;
	}
}

GLenum ShaderRef::GetShaderType()
{
	GLenum shaderType;

	Originals::gl_core::GetShaderiv(mId, GL_SHADER_TYPE, reinterpret_cast<GLint*>(&shaderType));
	return shaderType;
}

GLsizei ShaderRef::GetSourceLength()
{
	GLint sourceLength;

	Originals::gl_core::GetShaderiv(mId, GL_SHADER_SOURCE_LENGTH, &sourceLength);
	return sourceLength;
}

basic_string<GLchar> ShaderRef::GetSource()
{
	basic_string<GLchar> str;
	GLsizei length = GetSourceLength();

	// Reserve to include Null Terminator to be written.
	str.reserve(length + 1);

	Originals::gl_core::GetShaderSource(mId, length + 1, &length, &str[0]);

	// Remove written Null Terminator.
	str.pop_back();

	return str;
}

void ShaderRef::GetSource(GLsizei bufSize, GLsizei *length, GLchar *source)
{
	Originals::gl_core::GetShaderSource(mId, bufSize, length, source);
}

void ShaderRef::SetSource(GLsizei count, const GLchar *const *string, const GLint *length)
{
	if (GetShaderType() == GL_FRAGMENT_SHADER)
	{
		cout << "Ermergerh! A new Pokemanz! Fragment Shader, I choose you!" << endl;
	}

	Originals::gl_core::ShaderSource(mId, count, string, length);
}

void ShaderRef::Compile()
{
	Originals::gl_core::CompileShader(mId);
}
