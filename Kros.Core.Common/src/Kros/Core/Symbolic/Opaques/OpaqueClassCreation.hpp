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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassCreation_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassCreation_hpp

#include <set>
#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueClassCreation
	{
		static FiatDataClass symbolic_type();

		OpaqueClassInfo Info;

		// TODO: privateaccess(opaqueclass)->opaqueclassinit(opaqueclass)!
		Function ClassInitializer;

		explicit OpaqueClassCreation(const Struct& other);

		explicit OpaqueClassCreation
		(
			OpaqueClassInfo info,
			Function classInitializer
		);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"

#endif
