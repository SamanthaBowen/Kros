#ifndef Unicorn_Utils_Text_any_text_hpp
#define Unicorn_Utils_Text_any_text_hpp

#include "segment_type.hpp"
#include "utf.hpp"
#include "Unicorn/Utils/poly.hpp"

namespace Unicorn
{
namespace Utils
{
namespace Text
{
	class any_text_iterator;

	namespace detail
	{
		class any_text_impl;

		template <typename Text>
		class te_any_text_impl;
	}

	// TODO: Problem: This does not have proper value semantics.

	class any_text
	{
		private:
			poly<detail::any_text_impl> mImpl;

			template <typename Impl, typename... Args>
			std::unique_ptr<Impl> MakeImplementation(Args &&... args);
		public:
			template <typename String>
			any_text(String &&str) :
				mImpl(MakeImplementation<detail::te_any_text_impl<String>>(std::move(str)))
			{
			}

			template <typename String>
			any_text(String *str) :
				mImpl(MakeImplementation<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text(std::shared_ptr<String> str) :
				mImpl(MakeImplementation<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text(std::unique_ptr<String> str) :
				mImpl(MakeImplementation<detail::te_any_text_impl<String>>(str))
			{
			}

			operator utf8() const;
			operator utf32() const;

			size_t length(segment_type segmentType) const;
			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text_iterator insert(const any_text_iterator &itr, const any_text &text);
			any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last);
	};
}
}
}

#include "any_text_iterator.hpp"
#include "detail/te_any_text_impl.hpp"

template <typename Impl, typename... Args>
inline std::unique_ptr<Impl> Unicorn::Utils::Text::any_text::MakeImplementation(Args &&... args)
{
	return std::make_unique<Impl>(std::forward<Args>(args)...);
}

inline Unicorn::Utils::Text::any_text::operator utf8() const
{
	return mImpl->to_utf8();
}

inline Unicorn::Utils::Text::any_text::operator utf32() const
{
	return mImpl->to_utf32();
}

inline size_t Unicorn::Utils::Text::any_text::length(segment_type segmentType) const
{
	return mImpl->length(segmentType);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text::begin() const
{
	return mImpl->begin();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text::end() const
{
	return mImpl->end();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text::insert(const any_text_iterator &itr, const any_text &text)
{
	return mImpl->insert(itr, text);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text::erase(const any_text_iterator &first, const any_text_iterator &last)
{
	return mImpl->erase(first, last);
}

#endif
