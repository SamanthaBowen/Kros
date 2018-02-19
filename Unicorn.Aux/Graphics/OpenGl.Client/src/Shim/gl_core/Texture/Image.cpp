#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return Context::GetCurrent()->GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glGetTexImage(GLenum target, GLint level, GLenum format, GLenum type, GLvoid *img)
	{
		GetTextureTarget(target).GetImage(level, format, type, img);
	}

	// TODO: glTexImage*Multisample Variants

	void glTexImage1D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage1d(level, internalFormat, width, border, format, type, data);
	}

	void glTexImage2D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage2d(level, internalFormat, width, height, border, format, type, data);
	}

	void glTexImage3D(GLenum target, GLint level, GLint internalFormat, GLsizei width, GLsizei height, GLsizei depth, GLint border, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetImage3d(level, internalFormat, width, height, depth, border, format, type, data);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetTexImage);
DEFINE_PROCEDURE(glTexImage1D);
DEFINE_PROCEDURE(glTexImage2D);
DEFINE_PROCEDURE(glTexImage3D);
