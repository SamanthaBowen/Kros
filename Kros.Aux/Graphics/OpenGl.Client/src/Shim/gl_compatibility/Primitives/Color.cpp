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
#include <GL/gl.h>

#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	// TODO: All glColor* variants.

	void glColor4f(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
	{
		static bool called = false;
		static const auto original = Originals::GetOriginalGl<decltype(glColor4f)>("glColor4f");

		if (!called)
		{
			cout << "glColor4f called." << endl;
			called = true;
		}

		return original(red, green, blue, alpha);
	}

	void glColor4ub(GLubyte red, GLubyte green, GLubyte blue, GLubyte alpha)
	{
		static bool called = false;
		static const auto original = Originals::GetOriginalGl<decltype(glColor4ub)>("glColor4ub");

		if (!called)
		{
			cout << "Calling glColor4ub." << endl;
			called = true;
		}

		return original(red, green, blue, alpha);
	}
}
