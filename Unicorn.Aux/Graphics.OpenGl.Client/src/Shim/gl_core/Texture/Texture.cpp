#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

// TOOD: Move array_cast to Unicorn::Utils::OldCInterop

template <typename T>
static inline auto &ArrayCast(const T *values)
{
	return *reinterpret_cast<const T(*)[]>(values);
}

template <typename T>
static inline auto &ArrayCast(T *values)
{
	return *reinterpret_cast<T(*)[]>(values);
}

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

	void glGenTextures(GLsizei n, GLuint *textures)
	{
		GetTextureLayer()->CreateTextures(n, ArrayCast(textures));
	}

	void glDeleteTextures(GLsizei n, const GLuint *textures)
	{
		GetTextureLayer()->DeleteTextures(array_view(textures, n));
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
DEFINE_PROCEDURE(glGenTextures);
DEFINE_PROCEDURE(glDeleteTextures);
DEFINE_PROCEDURE(glTexBuffer);
DEFINE_PROCEDURE(glTexParameterf);
DEFINE_PROCEDURE(glTexParameteri);
DEFINE_PROCEDURE(glPixelStoref);
DEFINE_PROCEDURE(glPixelStorei);
