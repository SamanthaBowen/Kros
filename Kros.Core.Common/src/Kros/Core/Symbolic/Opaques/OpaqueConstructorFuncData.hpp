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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueConstructorFuncData_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConstructorFuncData_hpp

#include <string>

#include "Kros/Core/Symbolic/Function.hpp"
#include "ConstructorInfo.hpp"

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct OpaqueConstructorFuncData
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const OpaqueConstructorFuncData& rhs)
		{
			return lhs << rhs.to_string();
		}

		static FiatDataClass symbolic_type();

		ConstructorInfo Info;
		Function Implementation;

		OpaqueConstructorFuncData(ConstructorInfo info, Function implementation);
		explicit OpaqueConstructorFuncData(const Struct& other);

		explicit operator Struct() const;

		std::string to_string() const;
	};

	inline OpaqueConstructorFuncData::OpaqueConstructorFuncData(ConstructorInfo info, Function implementation) :
		Info(std::move(info)),
		Implementation(std::move(implementation))
	{
	}
};

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
