#ifndef Unicorn_Utils_Text_any_text_iterator_hpp
#define Unicorn_Utils_Text_any_text_iterator_hpp

#include <type_traits>
#include <utility>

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

		template <typename TextIter>
		class te_any_text_iterator_impl;
	}

	class any_text;

	class any_text_iterator
	{
		private:
			template <typename TextIter, typename... Args>
			std::unique_ptr<detail::te_any_text_iterator_impl<typename std::decay<TextIter>::type>> MakeImplementation(Args &&... args);
		public:
			any_text_iterator() = delete;

			any_text_iterator(const any_text_iterator &other);
			any_text_iterator(any_text_iterator &&other);

			template <typename TextIter, typename Enable = std::enable_if_t<!std::is_same<typename std::decay<TextIter>::type, any_text_iterator>::value>>
			any_text_iterator(TextIter &&iter) :
				mImpl(MakeImplementation<TextIter>(std::forward<TextIter>(iter)))
			{
			}

			~any_text_iterator();

			any_text_iterator &operator =(const any_text_iterator &other)
			{
				mImpl = other.mImpl;
				return *this;
			}

			any_text_iterator &operator =(any_text_iterator &&other)
			{
				mImpl = std::move(other.mImpl);
				return *this;
			}

			bool operator ==(const any_text_iterator &rhs) const;
			bool operator !=(const any_text_iterator &rhs) const;

			bool operator <(const any_text_iterator &rhs) const;
			bool operator <=(const any_text_iterator &rhs) const;

			char32_t get_codepoint() const;
			any_text get_character() const;
			any_text get_line() const;

			any_text_iterator &offset(segment_type type, ssize_t amount);
			any_text_iterator &align(segment_type type);

			size_t get_codeunit_index() const;
			size_t get_codepoint_index() const;
			size_t get_character_index() const;
			size_t get_line_index() const;
			size_t get_linechar_index() const;

			template <typename TextIter>
			TextIter &any_cast();

			template <typename TextIter>
			const TextIter &any_cast() const;
		private:
			poly<detail::any_text_iterator_impl> mImpl;
	};
}
}
}

#include "any_text.hpp"
#include "detail/te_any_text_iterator_impl.hpp"

template <typename TextIter, typename... Args>
inline
std::unique_ptr<Unicorn::Utils::Text::detail::te_any_text_iterator_impl<typename std::decay<TextIter>::type>>
Unicorn::Utils::Text::any_text_iterator::MakeImplementation(Args &&... args)
{
	return std::make_unique<detail::te_any_text_iterator_impl<typename std::decay<TextIter>::type>>(std::forward<Args>(args)...);
}

template <typename TextIter>
TextIter &Unicorn::Utils::Text::any_text_iterator::any_cast()
{
	return static_cast<detail::te_any_text_iterator_impl<TextIter>&>(*mImpl).mIter;
}

template <typename TextIter>
const TextIter &Unicorn::Utils::Text::any_text_iterator::any_cast() const
{
	return static_cast<const detail::te_any_text_iterator_impl<TextIter>&>(*mImpl).mIter;
}

#endif
