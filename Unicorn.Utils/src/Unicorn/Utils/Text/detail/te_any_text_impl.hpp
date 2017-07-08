#ifndef Unicorn_Utils_Text_detail_te_any_text_impl_hpp
#define Unicorn_Utils_Text_detail_te_any_text_impl_hpp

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
		public any_text_impl
	{
		private:
			static void NoOp(Text *arg0) {}

			std::shared_ptr<Text> mText;
		public:
			te_any_text_impl(Text &&text) :
				mText(std::make_shared<Text>(std::move(text)))
			{
			}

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

			virtual utf8 to_utf8() const override
			{
				return utf8(*mText);
			}

			virtual utf32 to_utf32() const override
			{
				return utf32(*mText);
			}

			virtual size_t length(segment_type segmentType) const override
			{
				return mText->length(segmentType);
			}

			virtual any_text_iterator begin() const override;
			virtual any_text_iterator end() const override;
			virtual any_text_iterator insert(const any_text_iterator &itr, const any_text &text) override;
			virtual any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) override;
	};
}
}
}
}

#include "Unicorn/Utils/Text/any_text_iterator.hpp"

template <typename Text>
inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::detail::te_any_text_impl<Text>::begin() const
{
	return mText->begin();
}

template <typename Text>
inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::detail::te_any_text_impl<Text>::end() const
{
	return mText->end();
}

template <typename Text>
inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::detail::te_any_text_impl<Text>::insert(const any_text_iterator &itr, const any_text &text)
{
	return mText->insert(itr, text);
}

template <typename Text>
inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::detail::te_any_text_impl<Text>::erase(const any_text_iterator &first, const any_text_iterator &last)
{
	return mText->erase(first, last);
}

#endif
