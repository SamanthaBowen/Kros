#include <Unicorn/Utils/Plusplus.hpp>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Plusplus;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

inline static QueryLayer *GetQueryLayer()
{
	return Context::GetCurrent()->GetQueryLayer();
}

inline static auto GetQuery(GLuint id)
{
	return GetQueryLayer()->GetQuery(id);
}

inline static auto GetQueryTarget(GLenum name)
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
		GetQueryLayer()->Create(n, as_array(ids));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteQueries);
DEFINE_PROCEDURE(glGenQueries);
