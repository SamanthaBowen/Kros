#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
inline static auto ArrayCast(const T *values)
{
	return reinterpret_cast<const T(*)[]>(values);
}

template <typename T>
inline static auto ArrayCast(T *values)
{
	return reinterpret_cast<T(*)[]>(values);
}

inline static QueryLayer *GetQueryLayer()
{
	return Context::GetCurrent()->GetQueryLayer();
}

inline static QueryRef GetQuery(GLuint id)
{
	return GetQueryLayer()->GetQuery(id);
}

inline static QueryTargetRef GetQueryTarget(GLenum name)
{
	return GetQueryLayer()->GetQueryTarget(name);
}

extern "C"
{
	void glDeleteQueries(GLsizei n, const GLuint *ids)
	{
		GetQueryLayer()->Delete(array_view(ids, n));
	}

	void glGenQueries(GLsizei n, GLuint *ids)
	{
		GetQueryLayer()->Create(n, *ArrayCast(ids));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteQueries);
DEFINE_PROCEDURE(glGenQueries);
