#include <iostream>

#include "Implementation/Context.hpp"
#include "Originals/gl_core.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glShaderSourceARB(GLuint shader, GLsizei count, const GLchar **string, const GLint *length)
	{
		cout << "Calling glShaderSourceARB." << endl;
		Context::CurrentContext->GetShaderLayer()->GetShader(shader).SetSource(count, string, length);
	}
}
