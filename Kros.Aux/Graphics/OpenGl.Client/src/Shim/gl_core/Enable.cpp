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

#include <iostream>

#include "Implementation/Context.hpp"
#include "Implementation/ProcedureMap.hpp"
#include <GL/glcorearb.h>

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl;
using namespace Kros::Aux::Graphics::OpenGl::detail;

static inline Context *GetContext()
{
	return Context::GetCurrent();
}

extern "C"
{
	GLboolean glIsEnabled(GLenum cap)
	{
		return GetContext()->GetIsEnabled(cap) ? GL_TRUE : GL_FALSE;
	}

	GLboolean glIsEnabledi(GLenum cap, GLuint index)
	{
		return GetContext()->GetIsEnabled(cap, index) ? GL_TRUE : GL_FALSE;
	}

	void glEnable(GLenum cap)
	{
		GetContext()->SetIsEnabled(cap, true);
	}

	void glDisable(GLenum cap)
	{
		GetContext()->SetIsEnabled(cap, false);
	}

	void glEnablei(GLenum cap, GLuint index)
	{
		GetContext()->SetIsEnabled(cap, index, true);
	}

	void glDisablei(GLenum cap, GLuint index)
	{
		GetContext()->SetIsEnabled(cap, index, false);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glIsEnabled);
DEFINE_PROCEDURE(glIsEnabledi);
DEFINE_PROCEDURE(glEnable);
DEFINE_PROCEDURE(glDisable);
DEFINE_PROCEDURE(glEnablei);
DEFINE_PROCEDURE(glDisablei);
