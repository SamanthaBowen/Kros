#ifndef Unicorn_Utils_Text_any_text_hpp
#define Unicorn_Utils_Text_any_text_hpp

#include "segment_type.hpp"
#include "utf.hpp"
#include "detail/any_text_impl.hpp"
#include "detail/te_any_text_impl.hpp"
#include "Unicorn/Utils/poly.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	class any_text_iterator;

	class any_text
	{
		private:
			poly<detail::any_text_impl> mImpl;
		public:
			template <typename String>
			any_text(String *str) :
				mImpl(std::make_unique<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text(std::shared_ptr<String> str) :
				mImpl(std::make_unique<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text(std::unique_ptr<String> str) :
				mImpl(std::make_unique<detail::te_any_text_impl<String>>(str))
			{
			}

			operator utf8() const
			{
				return mImpl->to_utf8();
			}

			operator utf32() const
			{
				return mImpl->to_utf32();
			}

			size_t length(segment_type segmentType) const
			{
				return mImpl->length(segmentType);
			}

			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text_iterator insert(const any_text_iterator &itr, const any_text &text) const;
			any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) const;
	};
}
}
}

#include <Unicorn/Utils/Text/any_text_iterator.hpp>

#endif
