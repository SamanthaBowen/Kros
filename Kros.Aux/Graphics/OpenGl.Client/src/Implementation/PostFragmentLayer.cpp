/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "PostFragmentLayer.hpp"

#include "Implementation/OriginalGet.hpp"
#include "Originals/gl_core/Enable.hpp"
#include "Originals/gl_core/PostFragment.hpp"

using namespace std;

using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

PostFragmentLayer::PostFragmentLayer()
{
}

bool PostFragmentLayer::GetIsBlendEnabled()
{
	return Originals::gl_core::IsEnabled(GL_BLEND) != GL_FALSE;
}

bool PostFragmentLayer::GetIsBufferBlendEnabled(GLuint buf)
{
	return Originals::gl_core::IsEnabledi(GL_BLEND, buf) != GL_FALSE;
}

void PostFragmentLayer::SetIsBlendEnabled(bool enabled)
{
	if (enabled)
		return Originals::gl_core::Enable(GL_BLEND);
	else
		return Originals::gl_core::Disable(GL_BLEND);
}

void PostFragmentLayer::SetIsBufferBlendEnabled(GLuint buf, bool enabled)
{
	if (enabled)
		return Originals::gl_core::Enablei(GL_BLEND, buf);
	else
		return Originals::gl_core::Disablei(GL_BLEND, buf);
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

	OriginalGet(GL_DEPTH_FUNC, &depthFunc);
	return depthFunc;
}

void PostFragmentLayer::SetDepthFunction(GLenum func)
{
	Originals::gl_core::DepthFunc(func);
}

bool PostFragmentLayer::GetIsDitheringEnabled()
{
	return Originals::gl_core::IsEnabled(GL_DITHER);
}

void PostFragmentLayer::SetIsDitheringEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_DITHER);
	else
		Originals::gl_core::Disable(GL_DITHER);
}

bool PostFragmentLayer::GetIsLogicOpEnabled()
{
	return Originals::gl_core::IsEnabled(GL_COLOR_LOGIC_OP);
}

void PostFragmentLayer::SetIsLogicOpEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_COLOR_LOGIC_OP);
	else
		Originals::gl_core::Disable(GL_COLOR_LOGIC_OP);
}

void PostFragmentLayer::SetLogicOp(GLenum logicOp)
{
	Originals::gl_core::LogicOp(logicOp);
}

bool PostFragmentLayer::GetIsMutlisamplingEnabled()
{
	return Originals::gl_core::IsEnabled(GL_MULTISAMPLE);
}

void PostFragmentLayer::SetIsMultisamplingEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_MULTISAMPLE);
	else
		Originals::gl_core::Disable(GL_MULTISAMPLE);
}

bool PostFragmentLayer::GetIsSampleCoverageEnabled()
{
	return Originals::gl_core::IsEnabled(GL_SAMPLE_COVERAGE);
}

void PostFragmentLayer::SetIsSampleCoverageEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_SAMPLE_COVERAGE);
	else
		Originals::gl_core::Disable(GL_SAMPLE_COVERAGE);
}

bool PostFragmentLayer::GetIsSampleAlphaToCoverageEnabled()
{
	return Originals::gl_core::IsEnabled(GL_SAMPLE_ALPHA_TO_COVERAGE);
}

void PostFragmentLayer::SetIsSampleAlphaToCoverageEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_SAMPLE_ALPHA_TO_COVERAGE);
	else
		Originals::gl_core::Disable(GL_SAMPLE_ALPHA_TO_COVERAGE);
}

bool PostFragmentLayer::GetIsSampleMaskEnabled()
{
	return Originals::gl_core::IsEnabled(GL_SAMPLE_MASK);
}

void PostFragmentLayer::SetIsSampleMaskEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_SAMPLE_MASK);
	else
		Originals::gl_core::Disable(GL_SAMPLE_MASK);
}

bool PostFragmentLayer::GetIsStencilTestEnabled()
{
	return Originals::gl_core::IsEnabled(GL_STENCIL_TEST);
}

void PostFragmentLayer::SetIsStencilTestEnabled(bool enabled)
{
	if (enabled)
		Originals::gl_core::Enable(GL_STENCIL_TEST);
	else
		Originals::gl_core::Disable(GL_STENCIL_TEST);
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
