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
#include <type_traits>

#define GLX_GLXEXT_PROTOTYPES
#include <GL/glx.h>
#include <GL/glxext.h>

#include "Implementation/ProcedureMap.hpp"
#include "Originals/Libraries.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::OpenGl::detail;

extern "C"
{
	add_pointer_t<void()> glXGetProcAddressARB(const GLubyte *procName)
	{
		static const auto original = Originals::GetOriginalGlx<decltype(glXGetProcAddressARB)>("glXGetProcAddressARB");

		// TODO: glXSwapIntervalSGI

		if (auto procedure = ProcedureMap::GetInstance().Get<void()>(string(reinterpret_cast<const char *>(procName))))
			return procedure;
		//else if (string((const char *)procName) == string("glXSwapIntervalSGI"))
		//	return glXGetProcAddressARB((const GLubyte *)"glXSwapIntervalEXT");
		else if (string((const char *)procName) == string("glXCreateContextAttribsARB"))
			return original(procName);
		else
		{
			// TODO: Reenable fallback, since this failure is just for testing.

			cout << "Shim Lookup for \"" << procName << "\" failed." << endl;
			std::terminate();

			//cout << "Shim Lookup for \"" << procName << "\" failed, falling back to original glXGetProcAddressARB." << endl;
			//return original(procName);
		}
	}
}
