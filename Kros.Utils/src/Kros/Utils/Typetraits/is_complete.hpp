#ifndef Kros_Utils_Typetraits_is_complete_hpp
#define Kros_Utils_Typetraits_is_complete_hpp

#include <type_traits>

namespace Kros::Utils
{
	template <typename T, typename Enable = void>
	struct is_complete :
		public std::false_type
	{
	};

	template <typename T>
	struct is_complete<T, std::enable_if_t<sizeof(T) == sizeof(T)>> :
		public std::true_type
	{
	};

	template <typename T>
	inline static constexpr const bool is_complete_v = is_complete<T>::value;
}

#endif
