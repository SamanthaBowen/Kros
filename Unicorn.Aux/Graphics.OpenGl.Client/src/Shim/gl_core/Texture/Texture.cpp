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

inline static TextureUnit GetTextureUnitByName(GLenum name)
{
	return GetTextureLayer()->GetTextureUnitByName(name);
}

inline static Texture GetTexture(GLuint id)
{
	return GetTextureLayer()->GetTexture(id);
}

inline static TextureTarget GetTextureTarget(GLenum name)
{
	return GetTextureLayer()->GetTextureTarget(TextureTargetName(name));
}

extern "C"
{
	void glActiveTexture(GLenum texture)
	{
		GetTextureLayer()->SetActiveTextureUnit(GetTextureUnitByName(texture));
	}

	void glBindTexture(GLenum target, GLuint texture)
	{
		GetTextureTarget(target).SetCurrentTexture(GetTexture(texture));
	}

	void glDeleteTextures(GLsizei n, const GLuint *textures)
	{
		GetTextureLayer()->DeleteTextures(array_view(textures, n));
	}

	void glGenTextures(GLsizei n, GLuint *textures)
	{
		GetTextureLayer()->CreateTextures(n, as_array(textures));
	}

	void glTexBuffer(GLenum target, GLenum internalFormat, GLuint buffer)
	{
		auto bufferObj = GetContext()->GetBufferObjectLayer()->GetBufferObject(buffer);

		GetTextureTarget(target).SetBuffer(internalFormat, bufferObj);
	}

	void glTexParameterf(GLenum target, GLenum pname, GLfloat param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glTexParameteri(GLenum target, GLenum pname, GLint param)
	{
		GetTextureTarget(target).SetParameter(pname, param);
	}

	void glPixelStoref(GLenum pname, GLfloat param)
	{
		GetTextureLayer()->SetPixelStorageMode(pname, param);
	}

	void glPixelStorei(GLenum pname, GLint param)
	{
		GetTextureLayer()->SetPixelStorageMode(pname, param);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glActiveTexture);
DEFINE_PROCEDURE(glBindTexture);
DEFINE_PROCEDURE(glDeleteTextures);
DEFINE_PROCEDURE(glGenTextures);
DEFINE_PROCEDURE(glTexBuffer);
DEFINE_PROCEDURE(glTexParameterf);
DEFINE_PROCEDURE(glTexParameteri);
DEFINE_PROCEDURE(glPixelStoref);
DEFINE_PROCEDURE(glPixelStorei);
