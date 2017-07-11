#ifndef Unicorn_Utils_Text_any_text_hpp
#define Unicorn_Utils_Text_any_text_hpp

#include <type_traits>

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

	class any_text;

	class any_text_base
	{
		private:
			template <typename Impl, typename... Args>
			static std::unique_ptr<Impl> MakeImplementation(Args &&... args);
		public:
			operator utf8() const;
			operator utf32() const;

			size_t length(segment_type segmentType) const;
			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text_iterator insert(const any_text_iterator &itr, const any_text &text);
			any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last);
		protected:
			poly<detail::any_text_impl> mImpl;

			any_text_base(std::unique_ptr<detail::any_text_impl> &&impl) :
				mImpl(std::move(impl))
			{
			}
	};

	class any_text :
		public any_text_base
	{
		public:
			template <typename String>
			any_text(const String &str) :
				any_text_base(MakeImplementation<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text(String &&str) :
				any_text_base(MakeImplementation<detail::te_any_text_impl<String>>(std::move(str)))
			{
			}

			template <typename String>
			any_text &operator =(const String &str)
			{
				mImpl = poly<detail::any_text_impl>(MakeImplementation<detail::te_any_text_impl<String>>(str));
			}

			template <typename String>
			any_text &operator =(String &&str)
			{
				mImpl = poly<detail::any_text_impl>(MakeImplementation<detail::te_any_text_impl<String>>(std::move(str)));
			}
	};

	class any_text_reference :
		public any_text_base
	{
		public:
			template <typename String>
			any_text_reference(String *str) :
				any_text_base(MakeImplementation<detail::te_any_text_impl<String>>(str))
			{
			}

			template <typename String>
			any_text &operator =(String *str)
			{
				mImpl = poly<detail::any_text_impl>(MakeImplementation<detail::te_any_text_impl<String>>(str));
			}
	};
}
}
}

#include "any_text_iterator.hpp"
#include "detail/te_any_text_impl.hpp"

template <typename Impl, typename... Args>
inline std::unique_ptr<Impl> Unicorn::Utils::Text::any_text_base::MakeImplementation(Args &&... args)
{
	return std::make_unique<Impl>(std::forward<Args>(args)...);
}

inline Unicorn::Utils::Text::any_text_base::operator utf8() const
{
	return mImpl->to_utf8();
}

inline Unicorn::Utils::Text::any_text_base::operator utf32() const
{
	return mImpl->to_utf32();
}

inline size_t Unicorn::Utils::Text::any_text_base::length(segment_type segmentType) const
{
	return mImpl->length(segmentType);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_base::begin() const
{
	return mImpl->begin();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_base::end() const
{
	return mImpl->end();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_base::insert(const any_text_iterator &itr, const any_text &text)
{
	return mImpl->insert(itr, text);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_base::erase(const any_text_iterator &first, const any_text_iterator &last)
{
	return mImpl->erase(first, last);
}

#endif
