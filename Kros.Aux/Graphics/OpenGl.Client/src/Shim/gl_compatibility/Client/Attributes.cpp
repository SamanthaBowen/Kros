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

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	void glPushAttrib(GLbitfield mask)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPushAttrib)>("glPushAttrib");

		cout << "Calling glPushAttrib." << endl;
		return original(mask);
	}

	void glPopAttrib()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPopAttrib)>("glPopAttrib");

		cout << "Calling glPopAttrib." << endl;
		return original();
	}

	void glPushClientAttrib(GLbitfield mask)
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPushClientAttrib)>("glPushClientAttrib");

		cout << "Calling glPushClientAttrib." << endl;
		return original(mask);
	}

	void glPopClientAttrib()
	{
		static const auto original = Originals::GetOriginalGl<decltype(glPopClientAttrib)>("glPopClientAttrib");

		cout << "Calling glPopClientAttrib." << endl;
		return original();
	}
}

#define DEFINE_PROCEDURE(name) static Kros::Aux::Graphics::OpenGl::detail::Procedure name ## _Procedure(#name, name)

DEFINE_PROCEDURE(glPushAttrib);
DEFINE_PROCEDURE(glPopAttrib);
DEFINE_PROCEDURE(glPushClientAttrib);
DEFINE_PROCEDURE(glPopClientAttrib);
