#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

static inline auto GetObject(GLenum identifier, GLuint name)
{
	return GetContext()->GetObject(identifier, name);
}

static inline auto GetObject(const void *ptr)
{
	return GetContext()->GetObject(ptr);
}

extern "C"
{
	void glGetObjectLabel(GLenum identifier, GLuint name, GLsizei bufSize, GLsizei *length, char *label)
	{
		GetObject(identifier, name).GetLabel(bufSize, length, label);
	}

	void glGetObjectPtrLabel(const void *ptr, GLsizei bufSize, GLsizei *length, char *label)
	{
		GetObject(ptr).GetLabel(bufSize, length, label);
	}

	void glObjectLabel(GLenum identifier, GLuint name, GLsizei length, const char *label)
	{
		GetObject(identifier, name).SetLabel(length, label);
	}

	void glObjectPtrLabel(const void *ptr, GLsizei length, const char *label)
	{
		GetObject(ptr).SetLabel(length, label);
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glGetObjectLabel);
DEFINE_PROCEDURE(glGetObjectPtrLabel);
DEFINE_PROCEDURE(glObjectLabel);
DEFINE_PROCEDURE(glObjectPtrLabel);
