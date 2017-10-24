#include "ViewportRef.hpp"

#include "Originals/gl_core.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void ViewportRef::SetDimensions(GLfloat x, GLfloat y, GLfloat w, GLfloat h)
{
	Originals::gl_core::ViewportIndexedf(Id, x, y, w, h);
}

void ViewportRef::SetDimensions(const GLfloat (&dimensions)[4])
{
	Originals::gl_core::ViewportIndexedfv(Id, &dimensions[0]);
}

void ViewportRef::SetDepthRange(GLdouble nearVal, GLdouble farVal)
{
	Originals::gl_core::DepthRangeIndexed(Id, nearVal, farVal);
}

void ViewportRef::SetScissor(GLint left, GLint bottom, GLsizei width, GLsizei height)
{
	Originals::gl_core::ScissorIndexed(Id, left, bottom, width, height);
}

void ViewportRef::SetScissor(const GLint (&scissor)[4])
{
	Originals::gl_core::ScissorIndexedv(Id, &scissor[0]);
}
