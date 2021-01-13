#include "TransformFeedbackTarget.hpp"
#include "Originals/gl_core.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

void TransformFeedbackTarget::SetCurrent(TransformFeedback transformFeedback)
{
	Originals::gl_core::BindTransformFeedback(Name, transformFeedback.Id);
}
