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

#ifndef Kros_Utils_Hash_hash_hpp
#define Kros_Utils_Hash_hash_hpp

#include <boost/functional/hash.hpp>

#include "hasher.hpp"

namespace Kros::Utils
{
	namespace detail
	{
		struct identity_hash
		{
			std::size_t Value;

			constexpr identity_hash(std::size_t value) :
				Value(value)
			{
			}
		};

		inline constexpr std::size_t hash_value(const identity_hash &ih)
		{
			return ih.Value;
		}

		template <typename... Ts>
		struct hash_accumulator;

		template <>
		struct hash_accumulator<>
		{
			inline constexpr std::size_t operator()(std::size_t seed)
			{
				return seed;
			}
		};

		template <typename T0, typename... TRemain>
		struct hash_accumulator<T0, TRemain...>
		{
			inline constexpr std::size_t operator()(std::size_t seed, T0 &&arg0, TRemain&&... argsRemain)
			{
				boost::hash_combine
				(
					seed,
					identity_hash
					(
						Utils::hasher< std::remove_cv_t< std::remove_reference_t<T0> > >()(arg0)
					)
				);
				return hash_accumulator<TRemain...>()(seed, std::forward<TRemain&&>(argsRemain)...);
			}
		};
	}

	/*!
		\brief Calculate a combined hash of a sequence of objects.

		\param args The objects to calculate the hashes for.
		\return The combined hash.
	*/
	template <typename... TArgs>
	inline constexpr std::size_t combined_hash(TArgs&&... args)
	{
		return detail::hash_accumulator<TArgs...>()(0, std::forward<TArgs&&>(args)...);
	}

	/*!
		\brief Calculate a combined hash of the elements of a collection.

		\param arg The collection.
		\return The combined hash.
	*/
	template <typename T, class ItemHasher>
	std::size_t collection_hash(T &&arg)
	{
		size_t seed = 0;

		for (auto &&item : arg)
		{
			boost::hash_combine
			(
				seed,
				detail::identity_hash(ItemHasher()(item))
			);
		}

		return seed;
	}

	/*!
		\brief Hash a collection and return an object that will result in the same hash.
	*/
	template <typename T, class ItemHasher = Utils::hasher<std::remove_cv_t< std::remove_reference_t<decltype(*std::declval<T>().begin())> >>>
	detail::identity_hash wrap_collection_to_hash(T &&arg)
	{
		return detail::identity_hash(collection_hash(std::forward<T>(arg)));
	}
}

#endif
