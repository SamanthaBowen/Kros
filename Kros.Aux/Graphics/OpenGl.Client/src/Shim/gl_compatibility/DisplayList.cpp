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
	GLuint glGenLists(GLsizei range)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glGenLists)>("glGenLists");

		cout << "Calling glGenLists." << endl;
		return original(range);
	}

	void glDeleteLists(GLuint list, GLsizei range)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glDeleteLists)>("glDeleteLists");

		cout << "Calling glDeleteLists." << endl;
		return original(list, range);
	}

	void glNewList(GLuint list, GLenum mode)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glNewList)>("glNewList");

		cout << "Calling glNewList." << endl;
		return original(list, mode);
	}

	void glEndList()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glEndList)>("glEndList");

		cout << "Calling glEndList." << endl;
		return original();
	}

	void glCallList(GLuint list)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glCallList)>("glCallList");

		return original(list);
	}

	void glCallLists(GLsizei n, GLenum type, const GLvoid *lists)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glCallLists)>("glCallLists");

		cout << "Calling glCallLists." << endl;
		return original(n, type, lists);
	}
}
