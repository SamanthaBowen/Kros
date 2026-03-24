/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Utils_Text_any_text_hpp
#define Kros_Utils_Text_any_text_hpp

#include <type_traits>

#include "Kros/Utils/Poly/poly_any.hpp"

#include "segment_type.hpp"
#include "utf.hpp"
#include "utf_view.hpp"

namespace Kros::Utils::Text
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

			any_text(utf8_view str);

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

#include "any_text_iterator.hpp"
#include "detail/te_any_text_impl.hpp"

namespace Kros::Utils::Text
{
	template <typename Text, typename... Args>
	inline std::unique_ptr<detail::te_any_text_impl<Text>> detail::MakeImplementation(Args &&... args)
	{
		return std::make_unique<detail::te_any_text_impl<Text>>(std::forward<Args>(args)...);
	}

	// TODO: Have utf8_view::iterator so type-erasure can work so we don't have to create a utf8 object.
	inline any_text::any_text(utf8_view str) :
		any_text(utf8(str))
	{
	}

	inline any_text::operator utf8() const
	{
		return to_utf8();
	}

	inline any_text::operator utf16() const
	{
		return to_utf16();
	}

	inline any_text::operator utf32() const
	{
		return to_utf32();
	}

	inline utf8 any_text::to_utf8() const
	{
		return mImpl->to_utf8();
	}

	inline utf16 any_text::to_utf16() const
	{
		return mImpl->to_utf16();
	}

	inline utf32 any_text::to_utf32() const
	{
		return mImpl->to_utf32();
	}

	inline size_t any_text::length(segment_type segmentType) const
	{
		return mImpl->length(segmentType);
	}

	inline any_text_iterator any_text::begin() const
	{
		return mImpl->begin();
	}

	inline any_text_iterator any_text::end() const
	{
		return mImpl->end();
	}

	inline any_text_iterator any_text::insert(const any_text_iterator &itr, const any_text &text)
	{
		return mImpl->insert(itr, text);
	}

	inline any_text_iterator any_text::erase(const any_text_iterator &first, const any_text_iterator &last)
	{
		return mImpl->erase(first, last);
	}

	inline any_text any_text::substr(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mImpl->substr(first, last);
	}

	inline any_text_reference::operator utf8() const
	{
		return to_utf8();
	}

	inline any_text_reference::operator utf32() const
	{
		return to_utf32();
	}

	inline utf8 any_text_reference::to_utf8() const
	{
		return mImpl->to_utf8();
	}

	inline utf32 any_text_reference::to_utf32() const
	{
		return mImpl->to_utf32();
	}

	inline size_t any_text_reference::length(segment_type segmentType) const
	{
		return mImpl->length(segmentType);
	}

	inline any_text_iterator any_text_reference::begin() const
	{
		return mImpl->begin();
	}

	inline any_text_iterator any_text_reference::end() const
	{
		return mImpl->end();
	}

	inline any_text any_text_reference::substr(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mImpl->substr(first, last);
	}

	inline any_text_iterator any_text_reference::insert(const any_text_iterator &itr, const any_text &text) const
	{
		return mImpl->insert(itr, text);
	}

	inline any_text_iterator any_text_reference::erase(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mImpl->erase(first, last);
	}

	inline const_any_text_reference::operator utf8() const
	{
		return to_utf8();
	}

	inline const_any_text_reference::operator utf32() const
	{
		return to_utf32();
	}

	inline utf8 const_any_text_reference::to_utf8() const
	{
		return mImpl->to_utf8();
	}

	inline utf32 const_any_text_reference::to_utf32() const
	{
		return mImpl->to_utf32();
	}

	inline size_t const_any_text_reference::length(segment_type segmentType) const
	{
		return mImpl->length(segmentType);
	}

	inline any_text_iterator const_any_text_reference::begin() const
	{
		return mImpl->begin();
	}

	inline any_text_iterator const_any_text_reference::end() const
	{
		return mImpl->end();
	}

	inline any_text const_any_text_reference::substr(const any_text_iterator &first, const any_text_iterator &last) const
	{
		return mImpl->substr(first, last);
	}
}

#endif
