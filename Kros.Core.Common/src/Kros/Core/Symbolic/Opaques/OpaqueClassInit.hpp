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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueClassInit_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueClassInit_hpp

#include <optional>
#include <set>
#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "Kros/Core/Symbolic/Nullable.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueClassInit
	{
		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		// TODO: _opaqueclass->void!
		Function Initializer;

		// TODO: nullable(nothing->constructor(_opaqueclass))
		Nullable<Function> StandardConstructorFunction;

		// TODO: opaquestubof(_opaqueclass)->void!
		Function Destructor;

		explicit OpaqueClassInit(const Struct& other);

		explicit OpaqueClassInit
		(
			Function initializer,
			std::optional<Function> standardConstructorFunction,
			Function destructor
		);

		explicit operator Struct() const;

		std::string to_string() const;
	};
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"

#endif
