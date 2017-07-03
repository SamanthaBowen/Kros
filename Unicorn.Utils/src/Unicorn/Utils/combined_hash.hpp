#ifndef Unicorn_Utils_combined_hash_hpp
#define Unicorn_Utils_combined_hash_hpp

#include <boost/functional/hash.hpp>

namespace Unicorn
{
namespace Utils
{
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

		inline std::size_t accum_hash(std::size_t seed)
		{
			return seed;
		}

		template <typename T0, typename... TRemain>
		std::size_t accum_hash(std::size_t seed, T0 &&arg0, TRemain&&... argsRemain)
		{
			boost::hash_combine
			(
				seed,
				identity_hash
				(
					std::hash< std::remove_cv_t< std::remove_reference_t<T0> > >()(arg0)
				)
			);
			return accum_hash(seed, argsRemain...);
		}
	}

	/*!
		\brief Calculate a combined hash of a sequence of objects.

		\param args The objects to calculate the hashes for.
		\return The combined hash.
	*/
	template <typename... TArgs>
	std::size_t combined_hash(TArgs&&... args)
	{
		return detail::accum_hash(0, args...);
	}
}
}

#endif
