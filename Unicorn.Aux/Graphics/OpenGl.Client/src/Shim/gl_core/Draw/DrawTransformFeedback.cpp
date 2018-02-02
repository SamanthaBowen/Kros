#include <iostream>

#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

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

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDrawTransformFeedback);
DEFINE_PROCEDURE(glDrawTransformFeedbackInstanced);
DEFINE_PROCEDURE(glDrawTransformFeedbackStream);
DEFINE_PROCEDURE(glDrawTransformFeedbackStreamInstanced);
