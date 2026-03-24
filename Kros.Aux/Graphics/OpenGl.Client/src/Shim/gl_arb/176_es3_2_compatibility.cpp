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

extern "C"
{
	// TODO: Implement (this is Tessellation related).

	void glPrimitiveBoundingBoxARB
	(
		GLfloat minX, GLfloat minY, GLfloat minZ, GLfloat minW,
		GLfloat maxX, GLfloat maxY, GLfloat maxZ, GLfloat maxW
	)
	{
		cerr << "glPrimitiveBoundingBoxARB not supported." << endl;
		std::terminate();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPrimitiveBoundingBoxARB);
