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

#ifndef Kros_Utils_Typetraits_underlying_type_hpp
#define Kros_Utils_Typetraits_underlying_type_hpp

#include <limits>
#include <type_traits>

namespace Kros::Utils
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Enum type traits containing the min and max values of enum type T.
		
		This is intended to be specialized.

		\tparam T The enum type.
	*/
	template <typename T>
	class enum_traits
	{
		public:
			static constexpr bool is_specialized = false;
			
			static constexpr T lowest();
			static constexpr T max();
	};
	
	template <typename T>
	constexpr T enum_traits<T>::lowest()
	{
		return T(std::numeric_limits<std::underlying_type_t<T>>::lowest());
	}
	
	template <typename T>
	constexpr T enum_traits<T>::max()
	{
		return T(std::numeric_limits<std::underlying_type_t<T>>::max());
	}
}

#endif
