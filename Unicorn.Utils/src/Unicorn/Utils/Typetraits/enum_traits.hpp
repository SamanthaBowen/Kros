#ifndef Unicorn_Utils_Typetraits_underlying_type_hpp
#define Unicorn_Utils_Typetraits_underlying_type_hpp

#include <limits>
#include <type_traits>

namespace Unicorn::Utils
{
	/*!
		\ingroup Unicorn_Cpp_Utils
		\brief Enum type traits containing the min and max values of enum type T.
		
		This is intended to be specialized.

		\tparam T The enum type.
	*/
	template <typename T>
	class enum_traits
	{
		public:
			static constexpr bool is_specialized = false;
			
			static constexpr T lowest();
			static constexpr T max();
	};
	
	template <typename T>
	constexpr T enum_traits<T>::lowest()
	{
		return T(std::numeric_limits<std::underlying_type_t<T>>::lowest());
	}
	
	template <typename T>
	constexpr T enum_traits<T>::max()
	{
		return T(std::numeric_limits<std::underlying_type_t<T>>::max());
	}
}

#endif
