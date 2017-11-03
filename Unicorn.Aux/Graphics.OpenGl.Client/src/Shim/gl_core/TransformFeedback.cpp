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

extern "C"
{
	void glBeginTransformFeedback(GLenum primitiveMode)
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->Begin(primitiveMode);
	}

	void glBindTransformFeedback(GLenum target, GLuint id)
	{
		auto transformFeedback = Context::CurrentContext->GetTransformFeedbackLayer()->GetTransformFeedback(id);

		Context::CurrentContext->GetTransformFeedbackLayer()->GetTransformFeedbackTarget(target).SetCurrent(transformFeedback);
	}

	void glDeleteTransformFeedbacks(GLsizei n, const GLuint *ids)
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->Delete(array_view(ids, n));
	}

	void glEndTransformFeedback()
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->End();
	}

	// TODO: glIsTransformFeedback

	void glGenTransformFeedbacks(GLsizei n, GLuint *ids)
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->Create(n, *ArrayCast(ids));
	}

	void glPauseTransformFeedback()
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->Pause();
	}

	void glResumeTransformFeedback()
	{
		Context::CurrentContext->GetTransformFeedbackLayer()->Resume();
	}
}

#define DEFINE_PROCEDURE(name) static Unicorn::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBeginTransformFeedback);
DEFINE_PROCEDURE(glBindTransformFeedback);
DEFINE_PROCEDURE(glDeleteTransformFeedbacks);
DEFINE_PROCEDURE(glEndTransformFeedback);
DEFINE_PROCEDURE(glGenTransformFeedbacks);
DEFINE_PROCEDURE(glPauseTransformFeedback);
DEFINE_PROCEDURE(glResumeTransformFeedback);
