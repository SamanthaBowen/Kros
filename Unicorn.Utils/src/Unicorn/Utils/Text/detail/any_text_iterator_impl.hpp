#ifndef Unicorn_Utils_Text_detail_any_text_iterator_impl_hpp
#define Unicorn_Utils_Text_detail_any_text_iterator_impl_hpp

#include "Unicorn/Utils/cloneable.hpp"
#include "Unicorn/Utils/equatable.hpp"
#include "Unicorn/Utils/Text/any_text.hpp"
#include "Unicorn/Utils/Text/segment_type.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	namespace detail
	{
		class any_text_iterator_impl :
			public cloneable<any_text_iterator_impl>, public equatable<any_text_iterator_impl>
		{
			public:
				virtual ~any_text_iterator_impl() = default;

				virtual bool operator <(const any_text_iterator_impl &rhs) const = 0;
				virtual bool operator <=(const any_text_iterator_impl &rhs) const = 0;

				virtual char32_t get_codepoint() const = 0;
				virtual any_text get_character() const = 0;
				virtual any_text get_line() const = 0;

				virtual void offset(segment_type type, ssize_t amount) = 0;
				virtual void align(segment_type type) = 0;

				virtual size_t get_codeunit_index() const = 0;
				virtual size_t get_codepoint_index() const = 0;
				virtual size_t get_character_index() const = 0;
				virtual size_t get_line_index() const = 0;
				virtual size_t get_linechar_index() const = 0;
		};
	}
}
}
}

#endif
