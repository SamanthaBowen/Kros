#ifndef Unicorn_Utils_Hash_is_hashable_hpp
#define Unicorn_Utils_Hash_is_hashable_hpp

#include <functional>
#include <boost/functional/hash.hpp>

namespace Unicorn::Utils
{
	/*!
		\brief A type trait to determine if objects of type T can be hashed by std::hash.

		\tparam T The type of the hashed object.
	*/
	template <typename T, typename Enable = void>
	struct is_std_hashable :
		public std::false_type
	{
	};

	template <typename T>
	struct is_std_hashable<T, std::void_t<decltype(std::hash<T>())>> :
		public std::true_type
	{
	};

	/*!
		\brief A type trait to determine if objects of type T can be hashed by a Boost-style argument-dependent lookup hash_value function.

		\tparam T The type of the hashed object.
	*/
	template <typename T, typename Enable = void>
	struct is_boost_hashable :
		public std::false_type
	{
	};

	template <typename T>
	struct is_boost_hashable<T, std::void_t<decltype(hash_value(std::declval<T>()))>> :
		public std::true_type
	{
	};

	template <typename T>
	constexpr bool is_std_hashable_v = is_std_hashable<T>::value;

	template <typename T>
	constexpr bool is_boost_hashable_v = is_boost_hashable<T>::value;
}

#endif
