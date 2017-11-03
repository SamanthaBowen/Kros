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

inline static QueryRef GetQuery(GLuint id)
{
	return Context::CurrentContext->GetQueryLayer()->GetQuery(id);
}

inline static QueryTargetRef GetQueryTarget(GLenum name)
{
	return Context::CurrentContext->GetQueryLayer()->GetQueryTarget(name);
}

extern "C"
{
	void glDeleteQueries(GLsizei n, const GLuint *ids)
	{
		Context::CurrentContext->GetQueryLayer()->Delete(array_view(ids, n));
	}

	void glGenQueries(GLsizei n, GLuint *ids)
	{
		Context::CurrentContext->GetQueryLayer()->Create(n, *ArrayCast(ids));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteQueries);
DEFINE_PROCEDURE(glGenQueries);
