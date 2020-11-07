#ifndef Unicorn_Utils_Typetraits_fast_value_hpp
#define Unicorn_Utils_Typetraits_fast_value_hpp

#include <type_traits>

namespace Unicorn::Utils
{
	namespace detail
	{
		template <typename T>
		using fast_var_return =
			std::conditional_t
			<
				sizeof(T) <= sizeof(T*),
				T,
				const T &
			>;

		template <typename T, typename Enabled = void>
		struct fast_const_arg
		{
			using type = T;
		};

		template <typename T>
		struct fast_const_arg<T, std::enable_if_t<sizeof(T) >= sizeof(T*)>>
		{
			using type = const T &;
		};

		template <typename Char, typename Traits>
		struct fast_const_arg<std::basic_string<Char, Traits>, void>
		{
			using type = std::basic_string_view<Char, Traits>;
		};

		template <typename Char, typename Traits>
		struct fast_const_arg<std::basic_string_view<Char, Traits>, void>
		{
			using type = std::basic_string_view<Char, Traits>;
		};
	}

	/*!
		\brief A type modifier for function results that are either returned by-reference or by-value depending on what's optimal.
	*/
	template <typename T>
	using fast_var_return_t =
		typename detail::fast_var_return<T>::type;

	/*!
		\brief A type modifier for arguments that are either passed by-reference or by-value depending on what's optimal.
	*/
	template <typename T>
	using fast_const_arg_t =
		typename detail::fast_const_arg<T>::type;
}

#endif
