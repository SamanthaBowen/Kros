#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core.hpp"

#define GL_GLEXT_PROTOTYPES
#include <GL/glext.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glGenFramebuffersEXT(GLsizei n, GLuint *ids)
	{
		cout << "Calling glGenFramebuffersEXT." << endl;
		glGenFramebuffers(n, ids);
	}

	void glDeleteFramebuffersEXT(GLsizei n, const GLuint *framebuffers)
	{
		cout << "Calling glDeleteFramebuffersEXT." << endl;
		glDeleteFramebuffers(n, framebuffers);
	}

	void glBindFramebufferEXT(GLenum target, GLuint framebuffer)
	{
		glBindFramebuffer(target, framebuffer);
	}

	// TODO: glFramebufferTexture<N>DEXT...

	void glFramebufferTexture1DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		glFramebufferTexture1D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture2DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level)
	{
		glFramebufferTexture2D(target, attachment, textarget, texture, level);
	}

	void glFramebufferTexture3DEXT(GLenum target, GLenum attachment, GLenum textarget, GLuint texture, GLint level, GLint zoffset)
	{
		glFramebufferTexture3D(target, attachment, textarget, texture, level, zoffset);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGenFramebuffersEXT);
DEFINE_PROCEDURE(glDeleteFramebuffersEXT);
DEFINE_PROCEDURE(glBindFramebufferEXT);
DEFINE_PROCEDURE(glFramebufferTexture2DEXT);
