#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

template <typename T>
using type = T;

template <size_t L, typename T>
static type<T[L]>& ArrayCast(T *array)
{
	return *reinterpret_cast<type<T[L]>*>(array);
}

extern "C"
{
	void glClipControl(GLenum origin, GLenum depth)
	{
		Context::CurrentContext->GetViewportLayer()->SetClipControl(origin, depth);
	}

	void glDepthRange(GLdouble nearVal, GLdouble farVal)
	{
		Context::CurrentContext->GetViewportLayer()->GetDefaultViewport().SetDepthRange(nearVal, farVal);
	}

	void glDepthRangef(GLfloat nearVal, GLfloat farVal)
	{
		Context::CurrentContext->GetViewportLayer()->GetDefaultViewport().SetDepthRange(nearVal, farVal);
	}

	void glDepthRangeArrayv(GLuint index, GLsizei count, const GLdouble *v)
	{
		for (GLuint i = index; i < index + count; ++i)
		{
			GLdouble nearVal = *(v++);
			GLdouble farVal = *(v++);

			Context::CurrentContext->GetViewportLayer()->GetViewport(i).SetDepthRange(nearVal, farVal);
		}
	}

	void glDepthRangeIndexed(GLuint index, GLdouble nearVal, GLdouble farVal)
	{
		Context::CurrentContext->GetViewportLayer()->GetViewport(index).SetDepthRange(nearVal, farVal);
	}

	void glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Context::CurrentContext->GetViewportLayer()->GetDefaultViewport().SetDimensions(x, y, width, height);
	}

	void glViewportArrayv(GLuint index, GLsizei count, const GLfloat *v)
	{
		for (GLuint i = index; i < index + count; ++i)
		{
			auto viewport = Context::CurrentContext->GetViewportLayer()->GetViewport(i);

			viewport.SetDimensions(ArrayCast<4>(v));
			v += 4;
		}
	}

	void glViewportIndexedf(GLuint index, GLfloat x, GLfloat y, GLfloat width, GLfloat height)
	{
		Context::CurrentContext->GetViewportLayer()->GetViewport(index).SetDimensions(x, y, width, height);
	}

	void glViewportIndexedfv(GLuint index, const GLfloat *v)
	{
		Context::CurrentContext->GetViewportLayer()->GetViewport(index).SetDimensions(ArrayCast<4>(v));
	}

	void glScissor(GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Context::CurrentContext->GetViewportLayer()->GetDefaultViewport().SetScissor(x, y, width, height);
	}

	void glScissorArray(GLuint index, GLsizei count, const GLint *v)
	{
		for (GLuint i = index; i < index + count; ++i)
		{
			auto viewport = Context::CurrentContext->GetViewportLayer()->GetViewport(i);

			viewport.SetScissor(ArrayCast<4>(v));
			v += 4;
		}
	}

	void glScissorIndexed(GLuint index, GLint x, GLint y, GLsizei width, GLsizei height)
	{
		Context::CurrentContext->GetViewportLayer()->GetViewport(index).SetScissor(x, y, width, height);
	}

	void glScissorIndexedv(GLuint index, const GLint *v)
	{
		Context::CurrentContext->GetViewportLayer()->GetViewport(index).SetScissor(ArrayCast<4>(v));
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glClipControl);
DEFINE_PROCEDURE(glDepthRange);
DEFINE_PROCEDURE(glDepthRangef);
DEFINE_PROCEDURE(glDepthRangeArrayv);
DEFINE_PROCEDURE(glDepthRangeIndexed);
DEFINE_PROCEDURE(glViewport);
DEFINE_PROCEDURE(glViewportArrayv);
DEFINE_PROCEDURE(glViewportIndexedf);
DEFINE_PROCEDURE(glViewportIndexedfv);
DEFINE_PROCEDURE(glScissor);
DEFINE_PROCEDURE(glScissorArray);
DEFINE_PROCEDURE(glScissorIndexed);
DEFINE_PROCEDURE(glScissorIndexedv);
