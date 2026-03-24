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

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline PostFragmentLayer *GetPostFragmentLayer()
{
	return Context::GetCurrent()->GetPostFragmentLayer();
}

extern "C"
{
	void glBlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		GetPostFragmentLayer()->SetBlendColor(red, green, blue, alpha);
	}

	void glBlendEquation(GLenum mode)
	{
		GetPostFragmentLayer()->SetBlendEquation(mode);
	}

	void glBlendEquationi(GLuint buf, GLenum mode)
	{
		GetPostFragmentLayer()->SetBufferBlendEquation(buf ,mode);
	}

	void glBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
	{
		GetPostFragmentLayer()->SetBlendEquation(modeRGB, modeAlpha);
	}

	void glBlendEquationSeparatei(GLuint buf, GLenum modeRGB, GLenum modeAlpha)
	{
		GetPostFragmentLayer()->SetBufferBlendEquation(buf, modeRGB, modeAlpha);
	}

	void glBlendFunc(GLenum sfactor, GLenum dfactor)
	{
		GetPostFragmentLayer()->SetBlendFunction(sfactor, dfactor);
	}

	void glBlendFunci(GLuint buf, GLenum sfactor, GLenum dfactor)
	{
		GetPostFragmentLayer()->SetBufferBlendFunction(buf, sfactor, dfactor);
	}

	void glBlendFuncSeparate(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		GetPostFragmentLayer()->SetBlendFunction(srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void glBlenFuncSeparatei(GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
	{
		GetPostFragmentLayer()->SetBufferBlendFunction(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
	}

	void glDepthFunc(GLenum func)
	{
		GetPostFragmentLayer()->SetDepthFunction(func);
	}

	void glLogicOp(GLenum opcode)
	{
		GetPostFragmentLayer()->SetLogicOp(opcode);
	}

	void glStencilFunc(GLenum func, GLint ref, GLuint mask)
	{
		GetPostFragmentLayer()->SetStencilFunction(func, ref, mask);
	}

	void glStencilFuncSeparate(GLenum face, GLenum func, GLint ref, GLuint mask)
	{
		GetPostFragmentLayer()->SetStencilFunction(face, func, ref, mask);
	}

	void glStencilOp(GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		GetPostFragmentLayer()->SetStencilOp(sfail, dpfail, dppass);
	}

	void glStencilOpSeparate(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
	{
		GetPostFragmentLayer()->SetStencilOp(face, sfail, dpfail, dppass);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glBlendColor);
DEFINE_PROCEDURE(glBlendEquation);
DEFINE_PROCEDURE(glBlendEquationi);
DEFINE_PROCEDURE(glBlendEquationSeparate);
DEFINE_PROCEDURE(glBlendEquationSeparatei);
DEFINE_PROCEDURE(glBlendFunc);
DEFINE_PROCEDURE(glBlendFunci);
DEFINE_PROCEDURE(glBlendFuncSeparate);
DEFINE_PROCEDURE(glBlenFuncSeparatei);
DEFINE_PROCEDURE(glDepthFunc);
DEFINE_PROCEDURE(glLogicOp);
DEFINE_PROCEDURE(glStencilFunc);
DEFINE_PROCEDURE(glStencilFuncSeparate);
DEFINE_PROCEDURE(glStencilOp);
DEFINE_PROCEDURE(glStencilOpSeparate);
