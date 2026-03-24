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

#ifndef Kros_Utils_Invertible_mapping_hpp
#define Kros_Utils_Invertible_mapping_hpp

#include <array>
#include <utility>

namespace Kros::Utils
{
	/*
	namespace detail
	{
		template <auto... Values>
		struct all_unique;

		template <>
		struct all_unique<>
		{
			static constexpr bool value = true;
		};

		template <typename T, T Value0, T... ValuesRemaining>
		struct all_unique<Value0, ValuesRemaining...>
		{
			static constexpr bool value =
				((Value0 != ValuesRemaining) and ... ) and
				all_unique<ValuesRemaining...>::value;
		};
	};
	*/

	namespace detail
	{
		template <typename Key, typename Value, size_t CasesCount>
		struct mapping_impl
		{
			std::array<std::pair<Key, Value>, CasesCount> cases;

			inline constexpr mapping_impl(std::array<std::pair<Key, Value>, CasesCount> cases) :
				cases(cases)
			{
			}

			inline constexpr mapping_impl(std::pair<Key, Value> (&cases)[CasesCount]) :
				cases(std::to_array(cases))
			{
			}

			inline constexpr const Value &operator()(const Key &obj) const
			{
				for (const auto &case_ : cases)
				{
					if (obj == case_.first)
						return case_.second;
				}

				throw std::invalid_argument("Case not found.");
			}
		};

		template <typename Key, typename Value>
		struct mapping_impl<Key, Value, 0>
		{
			inline constexpr mapping_impl()
			{
			}
		};
	}

	/*!
		\brief Get an invertible function object that maps from one set of values to another.

		Each argument should be an std::pair with the input as the first element and the output as the second element.
	*/
	inline constexpr auto mapping()
	{
		return
			detail::mapping_impl<void, void, 0>();
	}

	/*!
		\brief Get an invertible function object that maps from one set of values to another.

		Each argument should be an std::pair with the input as the first element and the output as the second element.
	*/
	template <typename Case0, typename... CasesRemaining>
	inline constexpr auto mapping(Case0&& case0, CasesRemaining&&... casesRemainings)
	{
		return
			detail::mapping_impl
			<
				decltype(case0.first),
				decltype(case0.second),
				1 + sizeof...(casesRemainings)
			>
			(
				std::array
				<
					std::pair
					<
						decltype(case0.first),
						decltype(case0.second)
					>,
					1 + sizeof...(casesRemainings)
				>
				{
					std::forward<Case0>(case0),
					std::forward<CasesRemaining>(casesRemainings)...
				}
			);
	}
}

#endif
