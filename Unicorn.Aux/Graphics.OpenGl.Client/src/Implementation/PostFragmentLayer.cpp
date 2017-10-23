#include "PostFragmentLayer.hpp"

#include "Implementation/Context.hpp"
#include "Originals/gl_core.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

PostFragmentLayer::PostFragmentLayer()
{
}

GLenum PostFragmentLayer::GetDepthFunction() const
{
	GLenum depthFunc;

	Context::OriginalGet(GL_DEPTH_FUNC, &depthFunc);
	return depthFunc;
}

void PostFragmentLayer::SetDepthFunction(GLenum func)
{
	Originals::gl_core::DepthFunc(func);
}

void PostFragmentLayer::SetStencilFunction(GLenum face, GLenum func, GLint ref, GLuint mask)
{
	Originals::gl_core::StencilFuncSeparate(face, func, ref, mask);
}

void PostFragmentLayer::SetStencilFunction(GLenum func, GLint ref, GLuint mask)
{
	SetStencilFunction(GL_FRONT_AND_BACK, func, ref, mask);
}

void PostFragmentLayer::SetStencilOp(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
{
	Originals::gl_core::StencilOpSeparate(face, sfail, dpfail, dppass);
}

void PostFragmentLayer::SetStencilOp(GLenum sfail, GLenum dpfail, GLenum dppass)
{
	SetStencilOp(GL_FRONT_AND_BACK, sfail, dpfail, dppass);
}
