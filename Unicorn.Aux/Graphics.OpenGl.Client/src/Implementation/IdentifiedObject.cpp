#include "IdentifiedObject.hpp"

#include "Originals/gl_core/Label.hpp"

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void IdentifiedObject::GetLabel(GLsizei bufSize, GLsizei *length, char *label)
{
	Originals::gl_core::GetObjectLabel(Namespace, Id, bufSize, length, label);
}

void IdentifiedObject::SetLabel(GLsizei length, const char *label)
{
	Originals::gl_core::ObjectLabel(Namespace, Id, length, label);
}
