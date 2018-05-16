#ifndef Unicorn_Utils_Text_any_text_hpp
#define Unicorn_Utils_Text_any_text_hpp

#include <type_traits>

#include "Unicorn/Utils/poly_any.hpp"

#include "segment_type.hpp"
#include "utf.hpp"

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
		class const_any_text_impl;

		template <typename Text>
		class te_any_text_impl;

		template <typename Text, typename... Args>
		std::unique_ptr<te_any_text_impl<Text>> MakeImplementation(Args &&... args);
	}

	/*!
		\brief A type-erased text object that can be converted to UTF-8.
	*/
	class any_text
	{
		private:
			poly_any<detail::any_text_impl> mImpl;
		public:
			using text_iterator = any_text_iterator;

			any_text(const any_text &other) = default;
			any_text(any_text &&other) = default;

			template <typename String>
			any_text(const String &str) :
				mImpl(detail::MakeImplementation<typename std::decay<String>::type>(str))
			{
			}

			template <typename String>
			any_text(String &&str) :
				mImpl(detail::MakeImplementation<typename std::decay<String>::type>(std::move(str)))
			{
			}

			template <size_t N>
			any_text(const char (&dataUtf8)[N]) :
				any_text(utf8(dataUtf8))
			{
			}

			template <typename String>
			any_text &operator =(const String &str)
			{
				mImpl = poly_any<detail::any_text_impl>(detail::MakeImplementation<typename std::decay<String>::type>(str));
			}

			template <typename String>
			any_text &operator =(String &&str)
			{
				mImpl = poly_any<detail::any_text_impl>(detail::MakeImplementation<typename std::decay<String>::type>(std::move(str)));
			}

			operator utf8() const;	//!< \brief Implicit Convert to UTF-8
			operator utf16() const;	//!< \brief Implicit Convert to UTF-16
			operator utf32() const;	//!< \brief Implicit Convert to UTF-32

			utf8 to_utf8() const;	//!< \brief Convert to UTF-8.
			utf16 to_utf16() const;	//!< \brief Convert to UTF-16.
			utf32 to_utf32() const;	//!< \brief Convert to UTF-32.

			size_t length(segment_type segmentType) const;	//!< \return The length of the text in segmentType units.
			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text substr(const text_iterator &first, const text_iterator &last) const;
			any_text_iterator insert(const any_text_iterator &itr, const any_text &text);
			any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last);
	};

	/*!
		\brief A type-erased reference to a text object that can be converted to UTF-8.
	*/
	class any_text_reference
	{
		private:
			// HACK: Don't propogate const.
			mutable poly_any<detail::any_text_impl> mImpl;
		public:
			using text_iterator = any_text_iterator;

			any_text_reference(const any_text_reference &other) = default;
			any_text_reference(any_text_reference &&other) = default;

			template <typename String>
			any_text_reference(String *str) :
				mImpl(detail::MakeImplementation<String>(str))
			{
			}

			template <typename String>
			any_text &operator =(String *str)
			{
				mImpl = poly_any<detail::any_text_impl>(detail::MakeImplementation<String>(str));
			}

			operator utf8() const;
			operator utf32() const;

			utf8 to_utf8() const;
			utf32 to_utf32() const;

			size_t length(segment_type segmentType) const;
			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text substr(const text_iterator &first, const text_iterator &last) const;
			any_text_iterator insert(const any_text_iterator &itr, const any_text &text) const;
			any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) const;
	};

	/*!
		\brief A type-erased readonly reference to a text object that can be converted to UTF-8.
	*/
	class const_any_text_reference
	{
		private:
			poly_any<detail::const_any_text_impl> mImpl;
		public:
			using text_iterator = any_text_iterator;

			const_any_text_reference(const const_any_text_reference &other) = default;
			const_any_text_reference(const_any_text_reference &&other) = default;

			template <typename String>
			const_any_text_reference(const String *str) :
				mImpl(detail::MakeImplementation<const String>(str))
			{
			}

			operator utf8() const;
			operator utf32() const;
			utf8 to_utf8() const;
			utf32 to_utf32() const;
			size_t length(segment_type segmentType) const;
			any_text_iterator begin() const;
			any_text_iterator end() const;
			any_text substr(const text_iterator &first, const text_iterator &last) const;
	};
}
}
}

#include "any_text_iterator.hpp"
#include "detail/te_any_text_impl.hpp"

template <typename Text, typename... Args>
inline std::unique_ptr<Unicorn::Utils::Text::detail::te_any_text_impl<Text>> Unicorn::Utils::Text::detail::MakeImplementation(Args &&... args)
{
	return std::make_unique<Unicorn::Utils::Text::detail::te_any_text_impl<Text>>(std::forward<Args>(args)...);
}

inline Unicorn::Utils::Text::any_text::operator utf8() const
{
	return to_utf8();
}

inline Unicorn::Utils::Text::any_text::operator utf16() const
{
	return to_utf16();
}

inline Unicorn::Utils::Text::any_text::operator utf32() const
{
	return to_utf32();
}

inline Unicorn::Utils::Text::utf8 Unicorn::Utils::Text::any_text::to_utf8() const
{
	return mImpl->to_utf8();
}

inline Unicorn::Utils::Text::utf16 Unicorn::Utils::Text::any_text::to_utf16() const
{
	return mImpl->to_utf16();
}

inline Unicorn::Utils::Text::utf32 Unicorn::Utils::Text::any_text::to_utf32() const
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

inline Unicorn::Utils::Text::any_text Unicorn::Utils::Text::any_text::substr(const any_text_iterator &first, const any_text_iterator &last) const
{
	return mImpl->substr(first, last);
}

inline Unicorn::Utils::Text::any_text_reference::operator utf8() const
{
	return to_utf8();
}

inline Unicorn::Utils::Text::any_text_reference::operator utf32() const
{
	return to_utf32();
}

inline Unicorn::Utils::Text::utf8 Unicorn::Utils::Text::any_text_reference::to_utf8() const
{
	return mImpl->to_utf8();
}

inline Unicorn::Utils::Text::utf32 Unicorn::Utils::Text::any_text_reference::to_utf32() const
{
	return mImpl->to_utf32();
}

inline size_t Unicorn::Utils::Text::any_text_reference::length(segment_type segmentType) const
{
	return mImpl->length(segmentType);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_reference::begin() const
{
	return mImpl->begin();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_reference::end() const
{
	return mImpl->end();
}

inline Unicorn::Utils::Text::any_text Unicorn::Utils::Text::any_text_reference::substr(const any_text_iterator &first, const any_text_iterator &last) const
{
	return mImpl->substr(first, last);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_reference::insert(const any_text_iterator &itr, const any_text &text) const
{
	return mImpl->insert(itr, text);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::any_text_reference::erase(const any_text_iterator &first, const any_text_iterator &last) const
{
	return mImpl->erase(first, last);
}

inline Unicorn::Utils::Text::const_any_text_reference::operator utf8() const
{
	return to_utf8();
}

inline Unicorn::Utils::Text::const_any_text_reference::operator utf32() const
{
	return to_utf32();
}

inline Unicorn::Utils::Text::utf8 Unicorn::Utils::Text::const_any_text_reference::to_utf8() const
{
	return mImpl->to_utf8();
}

inline Unicorn::Utils::Text::utf32 Unicorn::Utils::Text::const_any_text_reference::to_utf32() const
{
	return mImpl->to_utf32();
}

inline size_t Unicorn::Utils::Text::const_any_text_reference::length(segment_type segmentType) const
{
	return mImpl->length(segmentType);
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::const_any_text_reference::begin() const
{
	return mImpl->begin();
}

inline Unicorn::Utils::Text::any_text_iterator Unicorn::Utils::Text::const_any_text_reference::end() const
{
	return mImpl->end();
}

inline Unicorn::Utils::Text::any_text Unicorn::Utils::Text::const_any_text_reference::substr(const any_text_iterator &first, const any_text_iterator &last) const
{
	return mImpl->substr(first, last);
}

#endif
