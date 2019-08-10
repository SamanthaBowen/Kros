#ifndef Unicorn_Utils_Text_utf_view_hpp
#define Unicorn_Utils_Text_utf_view_hpp

// TODO: Move all text stuff from Utils::Text to just Utils.

#include "detail/text_base_view.hpp"

namespace Unicorn::Utils::Text
{
	class utf8_view;
	class utf16_view;
	class utf32_view;

	class utf8;

	utf8 operator +(const utf8 &lhs, utf8_view rhs);

	class utf8_view :
		public detail::text_base_view<char>
	{
		friend utf8 operator +(const utf8 &lhs, utf8_view rhs);

		public:
			constexpr utf8_view() = default;
			constexpr utf8_view(const utf8_view &obj) = default;
			constexpr utf8_view(const std::string_view &other);

			template <size_t N>
			constexpr utf8_view(const char (&data)[N]);

			constexpr explicit utf8_view(const char *data);
			constexpr utf8_view(const char *data, size_type count);
	};

	class utf16_view :
		public detail::text_base_view<char16_t>
	{
		public:
			constexpr utf16_view() = default;
			constexpr utf16_view(const utf16_view &obj) = default;
			constexpr utf16_view(const std::u16string_view &other);

			template <size_t N>
			constexpr utf16_view(const char16_t (&data)[N]);

			constexpr explicit utf16_view(const char16_t *data);
			constexpr utf16_view(const char16_t *data, size_type count);
	};

	class utf32_view :
		public detail::text_base_view<char32_t>
	{
		public:
			constexpr utf32_view() = default;
			constexpr utf32_view(const utf32_view &obj) = default;
			constexpr utf32_view(const std::u32string_view &other);

			template <size_t N>
			constexpr utf32_view(const char32_t (&data)[N]);

			constexpr explicit utf32_view(const char32_t *data);
			constexpr utf32_view(const char32_t *data, size_type count);
	};

	inline constexpr utf8_view::utf8_view(const std::string_view &other) :
		detail::text_base_view<char>(other)
	{
	}

	template <size_t N>
	inline constexpr utf8_view::utf8_view(const char (&data)[N]) :
		detail::text_base_view<char>(data)
	{
	}

	inline constexpr utf8_view::utf8_view(const char *data) :
		detail::text_base_view<char>(data)
	{
	}

	inline constexpr utf8_view::utf8_view(const char *data, size_type count) :
		detail::text_base_view<char>(data, count)
	{
	}

	inline constexpr utf16_view::utf16_view(const std::u16string_view &other) :
		detail::text_base_view<char16_t>(other)
	{
	}

	template <size_t N>
	inline constexpr utf16_view::utf16_view(const char16_t (&data)[N]) :
		detail::text_base_view<char16_t>(data)
	{
	}

	inline constexpr utf16_view::utf16_view(const char16_t *data) :
		detail::text_base_view<char16_t>(data)
	{
	}

	inline constexpr utf16_view::utf16_view(const char16_t *data, size_type count) :
		detail::text_base_view<char16_t>(data, count)
	{
	}

	inline constexpr utf32_view::utf32_view(const std::u32string_view &other) :
		detail::text_base_view<char32_t>(other)
	{
	}

	template <size_t N>
	inline constexpr utf32_view::utf32_view(const char32_t (&data)[N]) :
		detail::text_base_view<char32_t>(data)
	{
	}

	inline constexpr utf32_view::utf32_view(const char32_t *data) :
		detail::text_base_view<char32_t>(data)
	{
	}

	inline constexpr utf32_view::utf32_view(const char32_t *data, size_type count) :
		detail::text_base_view<char32_t>(data, count)
	{
	}
}

#endif
