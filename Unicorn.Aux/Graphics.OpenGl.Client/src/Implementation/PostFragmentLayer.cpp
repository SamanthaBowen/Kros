#include "PostFragmentLayer.hpp"

#include "Implementation/Context.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/PostFragment.hpp"

using namespace std;

using namespace Unicorn::Aux::Graphics::OpenGl::detail;

PostFragmentLayer::PostFragmentLayer()
{
}

void PostFragmentLayer::SetBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
	Originals::gl_core::BlendColor(red, green, blue, alpha);
}

void PostFragmentLayer::SetBlendEquation(GLenum mode)
{
	SetBlendEquation(mode, mode);
}

void PostFragmentLayer::SetBufferBlendEquation(GLuint buf, GLenum mode)
{
	SetBufferBlendEquation(buf, mode, mode);
}

void PostFragmentLayer::SetBlendEquation(GLenum modeRGB, GLenum modeAlpha)
{
	Originals::gl_core::BlendEquationSeparate(modeRGB, modeAlpha);
}

void PostFragmentLayer::SetBufferBlendEquation(GLuint buf, GLenum modeRGB, GLenum modeAlpha)
{
	Originals::gl_core::BlendEquationSeparatei(buf, modeRGB, modeAlpha);
}

void PostFragmentLayer::SetBlendFunction(GLenum sfactor, GLenum dfactor)
{
	SetBlendFunction(sfactor, dfactor, sfactor, dfactor);
}

void PostFragmentLayer::SetBufferBlendFunction(GLuint buf, GLenum sfactor, GLenum dfactor)
{
	SetBufferBlendFunction(buf, sfactor, dfactor, sfactor, dfactor);
}

void PostFragmentLayer::SetBlendFunction(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
{
	Originals::gl_core::BlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha);
}

void PostFragmentLayer::SetBufferBlendFunction(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
{
	Originals::gl_core::BlendFuncSeparatei(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
}

bool PostFragmentLayer::GetIsDepthTestEnabled() const
{
	return Originals::gl_core::IsEnabled(GL_DEPTH_TEST) != GL_FALSE;
}

void PostFragmentLayer::SetIsDepthTestEnabled(bool isEnabled)
{
	if (isEnabled)
		Originals::gl_core::Enable(GL_DEPTH_TEST);
	else
		Originals::gl_core::Disable(GL_DEPTH_TEST);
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

void PostFragmentLayer::SetLogicOp(GLenum logicOp)
{
	Originals::gl_core::LogicOp(logicOp);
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
