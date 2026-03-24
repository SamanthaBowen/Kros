/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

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

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetError);
