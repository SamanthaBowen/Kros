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

#ifndef Kros_Core_Symbolic_Standard_Functions_hpp
#define Kros_Core_Symbolic_Standard_Functions_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Lambda
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Body { Core::Subsymbol symbol(); }
		}

		namespace IntrinsicFunc
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ReturnProc
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Result { Core::Subsymbol symbol(); }
		}
	}
}

#endif
