#include "Implementation/ProcedureMap.hpp"
#include "Originals/gl_core/Texture.hpp"
#include <GL/gl.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: glTexStorage* Variants

	void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
	{
		Originals::gl_core::TexStorage2D(target, levels, internalformat, width, height);
	}

	void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)
	{
		Originals::gl_core::TexStorage3D(target, levels, internalformat, width, height, depth);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexStorage2D);
DEFINE_PROCEDURE(glTexStorage3D);
