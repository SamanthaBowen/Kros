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

#ifndef Kros_Utils_unaligned_hpp
#define Kros_Utils_unaligned_hpp

#include <type_traits>

namespace Kros::Utils
{
	/*!
		\brief Allows for the unaligned storage of trivial types, such as primitives.

		\tparam T The element type.
	*/
	template <typename T>
	class unaligned
	{
		static_assert(std::is_trivial_v<T>, "Kros::Utils::unaligned's argument must be trivial.");
		static_assert(std::is_trivially_destructible_v<T>, "Kros::Utils::unaligned's argument must be trivially destructible.");

		public:
			constexpr unaligned() = default;

			/*!
				\brief Construct and implicit cast from the normal element type.
			*/
			constexpr unaligned(T value);

			/*!
				\brief Implicit cast to the normal element type.
			*/
			constexpr operator T() const;

			/*!
				\brief Assign to value of normal element type.
			*/
			constexpr unaligned<T> &operator =(T value);
		private:
			char mData[sizeof(T)];
	};

	using unaligned_short = unaligned<short>;
	using unaligned_int = unaligned<int>;
	using unaligned_long = unaligned<long>;
	using unaligned_llong = unaligned<long long>;
	using unaligned_ushort = unaligned<unsigned short>;
	using unaligned_uint = unaligned<unsigned int>;
	using unaligned_ulong = unaligned<unsigned long>;
	using unaligned_ullong = unaligned<unsigned long long>;
	using unaligned_int16 = unaligned<int16_t>;
	using unaligned_int32 = unaligned<int32_t>;
	using unaligned_int64 = unaligned<int64_t>;
	using unaligned_uint16 = unaligned<uint16_t>;
	using unaligned_uint32 = unaligned<uint32_t>;
	using unaligned_uint64 = unaligned<uint64_t>;

	static_assert(sizeof(unaligned_uint64) == sizeof(uint64_t), "Kros::Utils::unaligned is broken (problem is likely not with library user).");
	static_assert(alignof(unaligned_uint64) == 1, "Kros::Utils::unaligned is broken (problem is likely not with library user).");

	template <typename T>
	inline constexpr unaligned<T>::unaligned(T value)
	{
		for (size_t i = 0; i < sizeof(T); ++i)
			mData[i] = reinterpret_cast<char*>(&value)[i];
	}

	template <typename T>
	inline constexpr unaligned<T>::operator T() const
	{
		T value;

		for (size_t i = 0; i < sizeof(T); ++i)
			reinterpret_cast<char*>(&value)[i] = mData[i];

		return value;
	}

	template <typename T>
	inline constexpr unaligned<T> &unaligned<T>::operator =(T value)
	{
		for (size_t i = 0; i < sizeof(T); ++i)
			mData[i] = reinterpret_cast<char*>(&value)[i];
	}
}

#endif
