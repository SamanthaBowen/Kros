#include "Viewport.hpp"

#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/Viewport.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::OpenGl;
using namespace Unicorn::Aux::Graphics::OpenGl::detail;

void Viewport::SetDimensions(GLfloat x, GLfloat y, GLfloat w, GLfloat h)
{
	Originals::gl_core::ViewportIndexedf(Id, x, y, w, h);
}

void Viewport::SetDimensions(const GLfloat (&dimensions)[4])
{
	Originals::gl_core::ViewportIndexedfv(Id, &dimensions[0]);
}

void Viewport::SetDepthRange(GLdouble nearVal, GLdouble farVal)
{
	Originals::gl_core::DepthRangeIndexed(Id, nearVal, farVal);
}

bool Viewport::GetIsScissorTestEnabled()
{
	return Originals::gl_core::IsEnabledi(GL_SCISSOR_TEST, Id);
}

void Viewport::SetIsScissorTestEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enablei(GL_SCISSOR_TEST, Id);
	else
		Originals::gl_core::Disablei(GL_SCISSOR_TEST, Id);
}

void Viewport::SetScissor(GLint left, GLint bottom, GLsizei width, GLsizei height)
{
	Originals::gl_core::ScissorIndexed(Id, left, bottom, width, height);
}

void Viewport::SetScissor(const GLint (&scissor)[4])
{
	Originals::gl_core::ScissorIndexedv(Id, &scissor[0]);
}
