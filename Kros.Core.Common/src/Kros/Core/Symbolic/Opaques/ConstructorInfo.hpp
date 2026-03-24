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

#ifndef Kros_Core_Symbolic_Opaques_ConstructorInfo_hpp
#define Kros_Core_Symbolic_Opaques_ConstructorInfo_hpp

#include <string>

namespace Kros::Core
{
	class FiatDataClass;
	class Struct;

	struct ConstructorInfo
	{
		template <typename S>
		friend auto& operator <<(S& lhs, const ConstructorInfo& rhs)
		{
			return lhs << rhs.to_string();
		}

		using direct_bases = std::tuple<>;
		static FiatDataClass symbolic_type();

		bool IsBase;
		bool IsConcrete;

		ConstructorInfo(bool isBase, bool isConcrete);
		explicit ConstructorInfo(const Struct& other);

		explicit operator Struct() const;

		std::string to_string() const;
	};

	inline ConstructorInfo::ConstructorInfo(bool isBase, bool isConcrete) :
		IsBase(isBase),
		IsConcrete(isConcrete)
	{
	}
};

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
