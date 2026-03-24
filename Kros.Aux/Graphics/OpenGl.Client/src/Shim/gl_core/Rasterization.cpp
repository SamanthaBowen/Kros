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

static inline RasterizationLayer *GetRasterizationLayer()
{
	return Context::GetCurrent()->GetRasterizationLayer();
}

extern "C"
{
	void glCullFace(GLenum mode)
	{
		GetRasterizationLayer()->SetCullFaces(mode);
	}

	void glFrontFace(GLenum mode)
	{
		GetRasterizationLayer()->SetFrontFace(mode);
	}

	void glPointSize(GLfloat size)
	{
		GetRasterizationLayer()->SetPointSize(size);
	}

	void glPolygonMode(GLenum face, GLenum mode)
	{
		GetRasterizationLayer()->SetPolygonMode(face, mode);
	}

	void glPolygonOffset(GLfloat factor, GLfloat units)
	{
		GetRasterizationLayer()->SetPolygonOffset(factor, units);
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glCullFace);
DEFINE_PROCEDURE(glFrontFace);
DEFINE_PROCEDURE(glPointSize);
DEFINE_PROCEDURE(glPolygonMode);
DEFINE_PROCEDURE(glPolygonOffset);
