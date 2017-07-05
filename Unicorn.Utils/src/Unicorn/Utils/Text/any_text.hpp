#ifndef Unicorn_Utils_Text_any_text_hpp
#define Unicorn_Utils_Text_any_text_hpp

#include "detail/any_text_impl.hpp"
#include "detail/te_any_text_impl.hpp"
#include "Unicorn/Utils/poly.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	template<typename Char>
	class any_text
	{
		private:
			poly<detail::any_text_impl<typename Char>> mImpl;
		public:
			using value_type = Char;
			using reference = value_type&;
			using const_reference = const value_type&;
			using size_type = size_t;

			template <typename String>
			any_text(String *str) :
				mImpl(make_unique<detail::te_any_text_impl<String>(str))
			{
			}

			template <typename String>
			any_text(std::shared_ptr<String> str) :
				mImpl(make_unique<detail::te_any_text_impl<String>(str))
			{
			}

			template <typename String>
			any_text(std::unique_ptr<String> str) :
				mImpl(make_unique<detail::te_any_text_impl<String>(str))
			{
			}

			reference at(size_type pos)
			{
				return mImpl.at(pos);
			}

			const_reference at(size_type pos) const
			{
				return mImpl.at(pos);
			}

			size_type size() const
			{
				return mImpl.size();
			}
	};
}
}
}

#endif
