#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include "Implementation/Context.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLenum glGetError()
	{
		auto error = Context::CurrentContext->PopError();

		switch (error)
		{
			case GL_NO_ERROR:
				break;
			case GL_INVALID_ENUM:
				cout << endl << "glGetError -> GL_INVALID_ENUM" << endl;
				break;
			case GL_INVALID_VALUE:
				cout << endl << "glGetError -> GL_INVALID_VALUE" << endl;
				break;
			case GL_INVALID_OPERATION:
				cout << endl << "glGetError -> GL_INVALID_OPERATION" << endl;
				break;
			case GL_INVALID_FRAMEBUFFER_OPERATION:
				cout << endl << "glGetError -> GL_INVALID_FRAMEBUFFER_OPERATION" << endl;
				break;
			case GL_OUT_OF_MEMORY:
				cout << endl << "glGetError -> GL_OUT_OF_MEMORY" << endl;
				break;
			case GL_STACK_UNDERFLOW:
				cout << endl << "glGetError -> GL_STACK_UNDERFLOW" << endl;
				break;
			case GL_STACK_OVERFLOW:
				cout << endl << "glGetError -> GL_STACK_OVERFLOW" << endl;
				break;
			default:
				cout << endl << "glGetError -> (unknown error)" << endl;
				break;
		}

		return error;
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetError);
