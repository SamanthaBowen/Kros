#ifndef Unicorn_Utils_Invertible_mapping_hpp
#define Unicorn_Utils_Invertible_mapping_hpp

#include <array>
#include <utility>

namespace Unicorn::Utils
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

	inline constexpr auto mapping()
	{
		return
			detail::mapping_impl<void, void, 0>();
	}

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
