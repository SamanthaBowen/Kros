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
	// TODO: glTexStorage* Variants

	void glTexStorage2D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
	{
		GetTextureTarget(target).SetStorage2d(levels, internalformat, width, height);
	}

	void glTexStorage3D(GLenum target, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height, GLsizei depth)
	{
		GetTextureTarget(target).SetStorage3d(levels, internalformat, width, height, depth);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glTexStorage2D);
DEFINE_PROCEDURE(glTexStorage3D);
