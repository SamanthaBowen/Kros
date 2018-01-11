#ifndef Unicorn_Utils_Typetraits_underlying_type_hpp
#define Unicorn_Utils_Typetraits_underlying_type_hpp

#include <type_traits>

namespace Unicorn
{
namespace Utils
{
namespace Typetraits
{
	template <typename T, typename Enable = void>
	struct underlying_type
	{
		using type = T;
	};

	template <typename T>
	struct underlying_type<T, std::enable_if_t<std::is_enum_v<T>>> :
		std::underlying_type<T>
	{
	};

	template <typename T>
	using underlying_type_t = typename underlying_type<T>::type;
}
}
}

#endif
