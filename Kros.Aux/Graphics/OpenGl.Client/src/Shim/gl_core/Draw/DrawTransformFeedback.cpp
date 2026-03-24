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

#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glDrawTransformFeedback(GLenum mode, GLuint id)
	{
		cerr << "glDrawTransformFeedback not supported." << endl;
		std::terminate();
	}

	void glDrawTransformFeedbackInstanced(GLenum mode, GLuint id, GLsizei instancecount)
	{
		cerr << "glDrawTransformFeedbackInstanced not supported." << endl;
		std::terminate();
	}

	void glDrawTransformFeedbackStream(GLenum mode, GLuint id, GLuint stream)
	{
		cerr << "glDrawTransformFeedbackStream not supported." << endl;
		std::terminate();
	}

	void glDrawTransformFeedbackStreamInstanced(GLenum mode, GLuint id, GLuint stream, GLsizei instancecount)
	{
		cerr << "glDrawTransformFeedbackStreamInstanced not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawTransformFeedback);
DEFINE_PROCEDURE(glDrawTransformFeedbackInstanced);
DEFINE_PROCEDURE(glDrawTransformFeedbackStream);
DEFINE_PROCEDURE(glDrawTransformFeedbackStreamInstanced);
