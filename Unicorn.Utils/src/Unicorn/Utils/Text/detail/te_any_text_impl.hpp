#ifndef Unicorn_Utils_Text_detail_te_any_text_impl_hpp
#define Unicorn_Utils_Text_detail_te_any_text_impl_hpp

#include <Unicorn/Utils/Text/any_text_iterator.hpp>
#include <memory>
#include "any_text_impl.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
namespace detail
{
	template<typename Text>
	class te_any_text_impl :
		any_text_impl
	{
		private:
			std::shared_ptr<Text> mText;

			void NoOp(Text *arg0) {}
		public:
			te_any_text_impl(Text *text) :
				mText(text, &NoOp)
			{
			}

			te_any_text_impl(const std::shared_ptr<Text> &text) :
				mText(text)
			{
			}

			te_any_text_impl(std::unique_ptr<Text> &&text) :
				mText(text.release())
			{
			}

			virtual ~te_any_text_impl() = default;

			virtual utf8 to_utf8() const
			{
				return utf8(mText);
			}

			virtual utf32 to_utf32() const
			{
				return utf32(mText);
			}

			virtual size_t length(segment_type segmentType) const
			{
				return mText->length(segmentType);
			}

			virtual any_text_iterator characters_begin() const
			{
				// TODO: Use custom character iterator.
			}

			virtual any_text_iterator characters_end() const
			{
				// TODO: Use custom character iterator.
			}
	};
}
}
}
}

#endif
