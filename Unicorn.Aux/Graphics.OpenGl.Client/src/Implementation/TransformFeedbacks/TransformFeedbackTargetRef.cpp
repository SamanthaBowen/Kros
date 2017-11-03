#include "TransformFeedbackTargetRef.hpp"

#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void TransformFeedbackTargetRef::SetCurrent(TransformFeedbackRef transformFeedback)
{
	Originals::gl_core::BindTransformFeedback(Name, transformFeedback.Id);
}
