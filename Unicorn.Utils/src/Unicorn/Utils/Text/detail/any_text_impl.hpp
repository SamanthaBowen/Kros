#ifndef Unicorn_Utils_Text_detail_any_text_impl_hpp
#define Unicorn_Utils_Text_detail_any_text_impl_hpp

namespace Unicorn
{
namespace Utils
{
namespace Text
{
namespace detail
{
	template<typename Char>
	class any_text_impl
	{
		public:
			using value_type = Char;
			using reference = value_type&;
			using const_reference = const value_type&;
			using size_type = size_t;

			virtual ~any_text_impl() = default;

			virtual reference at(size_type pos) = 0;
			virtual const_reference at(size_type pos) const = 0;

			virtual size_type size() const;
	};
}
}
}
}

#endif
