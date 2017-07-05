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
		any_text_impl<typename Text::value_type>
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

			virtual reference at(size_type pos)
			{
				return mText->at(pos);
			}

			virtual const_reference at(size_type pos) const
			{
				return mText->at(pos);
			}

			virtual size_type size() const
			{
				return mText->size();
			}
	};
}
}
}
}

#endif
