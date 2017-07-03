#ifndef Unicorn_Utils_Text_utf8_hpp
#define Unicorn_Utils_Text_utf8_hpp

#include <locale>
#include <string>

#include <boost/locale/encoding_utf.hpp>

#include "detail/text_base.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	class utf8;
	class utf32;

	/*!
		\brief An explicitly UTF-8 string that can be implicitly converted.
	*/
	class utf8 :
		public detail::text_base<std::string>
	{
		public:
			template <size_t N>
			utf8(const char (&data)[N]) :
				text_base(data)
			{
			}

			utf8() = default;
			utf8(std::string &&data);
			utf8(const utf32 &u32);
	};

	/*!
		\brief An explicitly UTF-32 string that can be implicitly converted.
	*/
	class utf32 :
		public detail::text_base<std::u32string>
	{
		public:
			template <size_t N>
			utf32(const char32_t (&data)[N]) :
				text_base(data)
			{
			}

			utf32() = default;
			utf32(std::u32string &&data);
			utf32(const utf8 &u8);
	};

	inline utf8::utf8(std::string &&data) :
		text_base(data)
	{
	}

	inline utf8::utf8(const utf32 &u32) :
		text_base(boost::locale::conv::utf_to_utf<char, char32_t>(u32))
	{
	}

	inline utf32::utf32(std::u32string &&data) :
		text_base(data)
	{
	}

	inline utf32::utf32(const utf8 &u8)  :
		text_base(boost::locale::conv::utf_to_utf<char32_t, char>(u8))
	{
	}
}
}
}

#endif
