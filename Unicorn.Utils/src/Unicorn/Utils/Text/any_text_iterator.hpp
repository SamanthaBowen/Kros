#ifndef Unicorn_Utils_Text_any_text_iterator_hpp
#define Unicorn_Utils_Text_any_text_iterator_hpp

#include "segment_type.hpp"
#include "Unicorn/Utils/poly.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	namespace detail
	{
		class any_text_iterator_impl;
	}

	class any_text;

	class any_text_iterator
	{
		public:
			char32_t get_codepoint() const;
			any_text get_character() const;

			any_text_iterator &offset(segment_type type, ssize_t amount);

			size_t get_codepoint_index() const;
			size_t get_character_index() const;
			size_t get_line_index() const;
			size_t get_linechar_index() const;
		private:
			poly<detail::any_text_iterator_impl> mImpl;
	};
}
}
}

#include "any_text.hpp"

#endif
