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
	void glBegin(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glBegin)>("glBegin");
		return original(mode);
	}

	void glEnd()
	{
		cerr << "Calling glEnd." << endl;

		static const auto original = Originals::GetOriginalGl<decltype(glEnd)>("glEnd");
		return original();
	}

	void glShadeModel(GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glShadeModel)>("glShadeModel");
		return original(mode);
	}
}
