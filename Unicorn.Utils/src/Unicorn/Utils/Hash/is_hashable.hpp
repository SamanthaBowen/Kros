#ifndef Unicorn_Utils_is_std_hashable_hpp
#define Unicorn_Utils_is_std_hashable_hpp

#include <functional>
#include <boost/functional/hash.hpp>

namespace Unicorn
{
namespace Utils
{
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
}

#endif
