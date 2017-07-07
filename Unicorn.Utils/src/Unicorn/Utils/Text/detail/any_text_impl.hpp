#ifndef Unicorn_Utils_Text_detail_any_text_impl_hpp
#define Unicorn_Utils_Text_detail_any_text_impl_hpp

#include <Unicorn/Utils/Text/any_text_iterator.hpp>
#include <cstddef>
#include "Unicorn/Utils/Text/segment_type.hpp"
#include "Unicorn/Utils/Text/utf.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
namespace detail
{
	class any_text_impl
	{
		public:
			virtual ~any_text_impl() = default;

			virtual utf8 to_utf8() const = 0;
			virtual utf32 to_utf32() const = 0;
			virtual size_t length(segment_type segmentType) const = 0;
			virtual any_text_iterator characters_begin() const = 0;
			virtual any_text_iterator characters_end() const = 0;
			virtual any_text_iterator insert(const any_text_iterator &itr, const any_text &text) const = 0;
			virtual any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) const = 0;
	};
}
}
}
}

#endif
