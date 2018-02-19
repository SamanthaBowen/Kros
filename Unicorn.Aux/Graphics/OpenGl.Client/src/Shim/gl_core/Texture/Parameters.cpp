#include <Unicorn/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Plusplus;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline TextureLayer *GetTextureLayer()
{
	return GetContext()->GetTextureLayer();
}

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glGetTexParameterfv(GLenum target, GLenum pname, GLfloat *params)
	{
		GetTextureTarget(target).GetParameter(pname, *reinterpret_cast<GLfloat (*)[]>(params));
	}

	void glGetTexParameteriv(GLenum target, GLenum pname, GLint *params)
	{
		GetTextureTarget(target).GetParameter(pname, *reinterpret_cast<GLint (*)[]>(params));
	}

	void glTexParameterf(GLenum target, GLenum pname, GLfloat param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glTexParameteri(GLenum target, GLenum pname, GLint param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glGetTexLevelParameterfv(GLenum target, GLint level, GLenum pname, GLfloat *params)
	{
		GetTextureTarget(target).GetLevelParameter(level, pname, *reinterpret_cast<GLfloat (*)[]>(params));
	}

	void glGetTexLevelParameteriv(GLenum target, GLint level, GLenum pname, GLint *params)
	{
		GetTextureTarget(target).GetLevelParameter(level, pname, *reinterpret_cast<GLint (*)[]>(params));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetTexParameterfv);
DEFINE_PROCEDURE(glGetTexParameteriv);
DEFINE_PROCEDURE(glTexParameterf);
DEFINE_PROCEDURE(glTexParameteri);
DEFINE_PROCEDURE(glGetTexLevelParameterfv);
DEFINE_PROCEDURE(glGetTexLevelParameteriv);
