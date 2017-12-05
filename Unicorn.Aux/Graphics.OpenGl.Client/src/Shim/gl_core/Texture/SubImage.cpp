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
	// TODO: glTexSubImage* Varients

	void glTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetSubImage2d(level, xoffset, yoffset, width, height, format, type, data);
	}

	void glTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLenum type, const GLvoid *data)
	{
		GetTextureTarget(target).SetSubImage3d(level, xoffset, yoffset, zoffset, width, height, depth, format, type, data);
	}

	// TODO: glCompressedTexSubImage* Varients

	void glCompressedTexSubImage2D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetCompressedSubImage2d(level, xoffset, yoffset, width, height, format, imageSize, data);
	}

	void glCompressedTexSubImage3D(GLenum target, GLint level, GLint xoffset, GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format, GLsizei imageSize, const GLvoid *data)
	{
		GetTextureTarget(target).SetComrpessedSubImage3d(level, xoffset, yoffset, zoffset, width, height, depth, format, imageSize, data);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexSubImage2D);
DEFINE_PROCEDURE(glTexSubImage3D);
DEFINE_PROCEDURE(glCompressedTexSubImage2D);
DEFINE_PROCEDURE(glCompressedTexSubImage3D);
