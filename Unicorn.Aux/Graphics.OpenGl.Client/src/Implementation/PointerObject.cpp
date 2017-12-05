#include "PointerObject.hpp"

#include "Originals/gl_core/Label.hpp"

using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void PointerObject<const void *>::GetLabel(GLsizei bufSize, GLsizei *length, char *label)
{
	Originals::gl_core::GetObjectPtrLabel(Pointer, bufSize, length, label);
}

void PointerObject<const void *>::SetLabel(GLsizei length, const char *label)
{
	Originals::gl_core::ObjectPtrLabel(Pointer, length, label);
}
