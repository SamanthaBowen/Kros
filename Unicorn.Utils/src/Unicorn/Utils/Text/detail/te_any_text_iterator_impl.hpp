#ifndef Unicorn_Utils_Text_detail_te_any_text_iterator_impl_hpp
#define Unicorn_Utils_Text_detail_te_any_text_iterator_impl_hpp

#include <Unicorn/Utils/Text/detail/any_text_iterator_impl.hpp>
#include <memory>

namespace Unicorn
{
namespace Utils
{
namespace Text
{
namespace detail
{
	template<typename CharIter>
	class te_any_text_iterator_impl :
		any_text_iterator_impl
	{
		private:
			CharIter mIter;
		public:
			te_any_text_iterator_impl(const CharIter &iter) :
				mIter(iter)
			{
			}

			virtual ~te_any_text_iterator_impl() = default;

			virtual char32_t get_codepoint() const override
			{
				return mIter.get_codepoint();
			}

			virtual any_text get_character() const override
			{
				return mIter.get_character();
			}

			virtual void offset(segment_type type, ssize_t amount) override
			{
				mIter.offset(type, amount);
			}

			virtual size_t get_character_index() const override
			{
				return mIter.get_character_index();
			}

			virtual size_t get_line_index() const override
			{
				return mIter.get_line_index();
			}

			virtual size_t get_linechar_index() const override
			{
				return mIter.get_linechar_index();
			}

	};
}
}
}
}

#endif
