#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline TextureLayer *GetTextureLayer()
{
	return Context::GetCurrent()->GetTextureLayer();
}

inline static TextureUnit GetTextureUnitById(GLuint id)
{
	return GetTextureLayer()->GetTextureUnitById(id);
}

inline static Sampler GetSampler(GLuint id)
{
	return GetTextureLayer()->GetSampler(id);
}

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

extern "C"
{
	void glBindSampler(GLuint unit, GLuint sampler)
	{
		GetTextureUnitById(unit).SetCurrentSampler(GetSampler(sampler));
	}

	void glDeleteSamplers(GLsizei n, const GLuint *samplers)
	{
		GetTextureLayer()->DeleteSamplers(array_view(samplers, n));
	}

	void glGenSamplers(GLsizei n, GLuint *samplers)
	{
		GetTextureLayer()->CreateSamplers(n, ArrayCast(samplers));
	}

	void glSamplerParameterf(GLuint sampler, GLenum pname, GLfloat param)
	{
		GetSampler(sampler).SetParameter(pname, param);
	}

	void glSamplerParameteri(GLuint sampler, GLenum pname, GLint param)
	{
		GetSampler(sampler).SetParameter(pname, param);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBindSampler);
DEFINE_PROCEDURE(glDeleteSamplers);
DEFINE_PROCEDURE(glGenSamplers);
DEFINE_PROCEDURE(glSamplerParameterf);
DEFINE_PROCEDURE(glSamplerParameteri);
