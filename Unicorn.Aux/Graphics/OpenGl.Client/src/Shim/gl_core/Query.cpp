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

inline static auto GetBufferObject(GLuint id)
{
	return Context::GetCurrent()->GetBufferObjectLayer()->GetBufferObject(id);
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

	void glGetQueryBufferObjectiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferInt(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjectuiv(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferUint(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjecti64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferInt64(GetBufferObject(buffer), pname, offset);
	}

	void glGetQueryBufferObjectui64v(GLuint id, GLuint buffer, GLenum pname, GLintptr offset)
	{
		GetQuery(id).WriteParameterToBufferUint64(GetBufferObject(buffer), pname, offset);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glDeleteQueries);
DEFINE_PROCEDURE(glGenQueries);
DEFINE_PROCEDURE(glGetQueryBufferObjectiv);
DEFINE_PROCEDURE(glGetQueryBufferObjectuiv);
DEFINE_PROCEDURE(glGetQueryBufferObjecti64v);
DEFINE_PROCEDURE(glGetQueryBufferObjectui64v);
