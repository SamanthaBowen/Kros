#ifndef Unicorn_Utils_Text_is_mutable_text_hpp
#define Unicorn_Utils_Text_is_mutable_text_hpp

#include <type_traits>

#include "any_text.hpp"

namespace Unicorn::Utils::Text
{
	namespace detail
	{
		template <typename...>
		using void_t = void;
	}

	/*!
		\brief Type trait of whether Text has a text iterator and has insert and erase member functions.
	*/
	template <class Text, class I = typename std::decay_t<Text>::text_iterator, class T = typename std::decay_t<Text>, class = void>
	struct is_mutable_text : std::false_type {};

	template <class Text, class I, class T>
	struct is_mutable_text
	<
		Text, I, T,
		detail::void_t
		<
			decltype(std::declval<Text&>().insert(std::declval<I>(), std::declval<T>())),
			decltype(std::declval<Text&>().erase(std::declval<I>(), std::declval<I>()))
		>
	> : std::true_type {};

	template <typename Text>
	constexpr bool is_mutable_text_v = is_mutable_text<Text>::value;

	static_assert(is_mutable_text_v<any_text> == true, "Bad SFINAE Setup");
}

#endif
