#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	GLenum glGetError()
	{
		auto error = Context::GetCurrent()->PopError();

		/*switch (error)
		{
			case GL_NO_ERROR:
				break;
			case GL_INVALID_ENUM:
				cerr << endl << "glGetError -> GL_INVALID_ENUM" << endl;
				break;
			case GL_INVALID_VALUE:
				cerr << endl << "glGetError -> GL_INVALID_VALUE" << endl;
				break;
			case GL_INVALID_OPERATION:
				cerr << endl << "glGetError -> GL_INVALID_OPERATION" << endl;
				break;
			case GL_INVALID_FRAMEBUFFER_OPERATION:
				cerr << endl << "glGetError -> GL_INVALID_FRAMEBUFFER_OPERATION" << endl;
				break;
			case GL_OUT_OF_MEMORY:
				cerr << endl << "glGetError -> GL_OUT_OF_MEMORY" << endl;
				break;
			case GL_STACK_UNDERFLOW:
				cerr << endl << "glGetError -> GL_STACK_UNDERFLOW" << endl;
				break;
			case GL_STACK_OVERFLOW:
				cerr << endl << "glGetError -> GL_STACK_OVERFLOW" << endl;
				break;
			default:
				cerr << endl << "glGetError -> (unknown error)" << endl;
				break;
		}*/

		return error;
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetError);
