#ifndef Unicorn_Utils_combined_hash_hpp
#define Unicorn_Utils_combined_hash_hpp

#include <boost/functional/hash.hpp>

namespace Unicorn
{
namespace Utils
{
	template <typename T>
	struct hasher;

	namespace detail
	{
		struct identity_hash
		{
			std::size_t Value;

			identity_hash(std::size_t value) :
				Value(value)
			{
			}
		};

		inline std::size_t hash_value(const identity_hash &ih)
		{
			return ih.Value;
		}

		template <typename... Ts>
		struct hash_accumulator;

		template <>
		struct hash_accumulator<>
		{
			inline std::size_t operator()(std::size_t seed)
			{
				return seed;
			}
		};

		template <typename T0, typename... TRemain>
		struct hash_accumulator<T0, TRemain...>
		{
			inline std::size_t operator()(std::size_t seed, T0 &&arg0, TRemain&&... argsRemain)
			{
				boost::hash_combine
				(
					seed,
					identity_hash
					(
						std::hash< std::remove_cv_t< std::remove_reference_t<T0> > >()(arg0)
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
	std::size_t combined_hash(TArgs&&... args)
	{
		return detail::hash_accumulator<TArgs...>()(0, std::forward<TArgs&&>(args)...);
	}

	template <template<typename T> class Hasher = Utils::hasher, typename T>
	std::size_t collection_hash(T &&arg)
	{
		size_t seed = 0;

		for (auto &&item : arg)
		{
			boost::hash_combine
			(
				seed,
				detail::identity_hash(Hasher< std::remove_cv_t< std::remove_reference_t<decltype(item)> > >()(item))
			);
		}

		return seed;
	}

	template <typename T>
	struct hasher
	{
		size_t operator()(const T &obj) const
		{
			return std::hash<T>()(obj);
		}
	};

	template <typename T0, typename T1>
	struct hasher<std::pair<T0, T1>>
	{
		size_t operator()(const std::pair<T0, T1> &obj) const
		{
			return combined_hash(obj.first, obj.second);
		}
	};

	/*template <typename T>
	struct hasher<T, std::void_t<decltype(begin(std::declval<T>()), ++begin(std::declval<T>()), end(std::declval<T>()))>>
	{
		size_t operator()(const T &obj) const
		{
			return collection_hash(obj);
		}
	};*/
}
}

#endif
