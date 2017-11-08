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

static inline TransformFeedbackLayer *GetTransformFeedbackLayer()
{
	return Context::GetCurrent()->GetTransformFeedbackLayer();
}

extern "C"
{
	void glBeginTransformFeedback(GLenum primitiveMode)
	{
		GetTransformFeedbackLayer()->Begin(primitiveMode);
	}

	void glBindTransformFeedback(GLenum target, GLuint id)
	{
		auto transformFeedback = GetTransformFeedbackLayer()->GetTransformFeedback(id);

		GetTransformFeedbackLayer()->GetTransformFeedbackTarget(target).SetCurrent(transformFeedback);
	}

	void glDeleteTransformFeedbacks(GLsizei n, const GLuint *ids)
	{
		GetTransformFeedbackLayer()->Delete(array_view(ids, n));
	}

	void glEndTransformFeedback()
	{
		GetTransformFeedbackLayer()->End();
	}

	// TODO: glIsTransformFeedback

	void glGenTransformFeedbacks(GLsizei n, GLuint *ids)
	{
		GetTransformFeedbackLayer()->Create(n, *ArrayCast(ids));
	}

	void glPauseTransformFeedback()
	{
		GetTransformFeedbackLayer()->Pause();
	}

	void glResumeTransformFeedback()
	{
		GetTransformFeedbackLayer()->Resume();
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
