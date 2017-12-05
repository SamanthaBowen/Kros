#include "TransformFeedbackLayer.hpp"

#include "Originals/gl_core/TransformFeedback.hpp"

using namespace std;
using namespace Unicorn::Utils;

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void TransformFeedbackLayer::Create(GLsizei n, GLuint (&out)[])
{
	Originals::gl_core::GenTransformFeedbacks(n, &(out[0]));
}

void TransformFeedbackLayer::Delete(array_view<GLuint> transformFeedbacks)
{
	Originals::gl_core::DeleteTransformFeedbacks(transformFeedbacks.size(), transformFeedbacks.data());
}

void TransformFeedbackLayer::Begin(GLenum primitiveMode)
{
	Originals::gl_core::BeginTransformFeedback(primitiveMode);
}

void TransformFeedbackLayer::End()
{
	Originals::gl_core::EndTransformFeedback();
}

void TransformFeedbackLayer::Pause()
{
	Originals::gl_core::PauseTransformFeedback();
}

void TransformFeedbackLayer::Resume()
{
	Originals::gl_core::ResumeTransformFeedback();
}
