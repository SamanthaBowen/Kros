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

#ifndef Kros_Utils_Text_any_text_iterator_hpp
#define Kros_Utils_Text_any_text_iterator_hpp

#include <type_traits>
#include <utility>

#include "Kros/Utils/Poly/poly_any.hpp"

#include "segment_type.hpp"

namespace Kros::Utils::Text
{
	namespace detail
	{
		class any_text_iterator_impl;

		template <typename TextIter>
		class te_any_text_iterator_impl;
	}

	class any_text;

	/*!
		\brief A type-erased iterator of some text object.

		Text processing is much harder than even I realized. These iterators are a useful tool that distinguish
		between Unicode Code Points and Characters (also called Grapheme Clusters).
	*/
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

			// TODO: Replace with <=>
			bool operator <(const any_text_iterator &rhs) const;
			bool operator <=(const any_text_iterator &rhs) const;

			char32_t get_codepoint() const;	//!< \return If this is aligned to a Unicode Code Point, the Code Point.
			any_text get_character() const;	//!< \return If this is aligned to a Character, the Character.
			any_text get_line() const;		//!< \return If this is aligned to a Line, the Line.

			any_text_iterator &offset(segment_type type, ssize_t amount);	//!< \breif Offset this by amount of segments.
			any_text_iterator &align(segment_type type);					//!< \breif Align this to the begining of the current segment.

			size_t get_codeunit_index() const;	//!< \return The number of Code Units (smallest unit of the text) before this.
			size_t get_codepoint_index() const;	//!< \return If this is aligned to a Unicode Code Point, the number of Code Points before this.
			size_t get_character_index() const;	//!< \return If this is aligned to a Character, the number of Characters before this.
			size_t get_line_index() const;		//!< \return If this is aligned to a Line, the number of line breaks before this.
			size_t get_linechar_index() const;	//!< \return If this is aligned to a Character, the number of Characters before this on the same line as this.

			/*!
				\brief Get the underlying text iterator.

				\tparam TextIter The underlying text iterator's type.
				\return The underlying text iterator.
			*/
			template <typename TextIter>
			TextIter &any_cast();

			/*!
				\brief Get the underlying text iterator.

				\tparam TextIter The underlying text iterator's type.
				\return The underlying text iterator.
			*/
			template <typename TextIter>
			const TextIter &any_cast() const;
		private:
			poly_any<detail::any_text_iterator_impl> mImpl;
	};
}

#include "any_text.hpp"
#include "detail/te_any_text_iterator_impl.hpp"

namespace Kros::Utils::Text
{
	template <typename TextIter, typename... Args>
	inline
	std::unique_ptr<detail::te_any_text_iterator_impl<typename std::decay<TextIter>::type>>
	any_text_iterator::MakeImplementation(Args &&... args)
	{
		return std::make_unique<detail::te_any_text_iterator_impl<typename std::decay<TextIter>::type>>(std::forward<Args>(args)...);
	}

	template <typename TextIter>
	TextIter &any_text_iterator::any_cast()
	{
		return static_cast<detail::te_any_text_iterator_impl<TextIter>&>(*mImpl).mIter;
	}

	template <typename TextIter>
	const TextIter &any_text_iterator::any_cast() const
	{
		return static_cast<const detail::te_any_text_iterator_impl<TextIter>&>(*mImpl).mIter;
	}
}

#endif
