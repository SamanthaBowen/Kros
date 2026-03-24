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

#ifndef Kros_Utils_Text_detail_any_text_impl_hpp
#define Kros_Utils_Text_detail_any_text_impl_hpp

#include <cstddef>
#include "Kros/Utils/cloneable.hpp"
#include "Kros/Utils/Text/any_text_iterator.hpp"
#include "Kros/Utils/Text/segment_type.hpp"
#include "Kros/Utils/Text/utf.hpp"

namespace Kros::Utils::Text
{
	class any_text;

	namespace detail
	{
		class const_any_text_impl
		{
			public:
				virtual ~const_any_text_impl() = default;

				virtual const_any_text_impl *clone() const& = 0;
				virtual const_any_text_impl *clone() && = 0;

				virtual utf8 to_utf8() const = 0;
				virtual utf16 to_utf16() const = 0;
				virtual utf32 to_utf32() const = 0;
				virtual size_t length(segment_type segmentType) const = 0;
				virtual any_text_iterator begin() const = 0;
				virtual any_text_iterator end() const = 0;
				virtual any_text substr(const any_text_iterator &first, const any_text_iterator &last) const = 0;

		};

		class any_text_impl :
			public const_any_text_impl
		{
			public:
				virtual ~any_text_impl() = default;

				virtual any_text_impl *clone() const& override = 0;
				virtual any_text_impl *clone() && override = 0;

				virtual any_text_iterator insert(const any_text_iterator &itr, const any_text &text) = 0;
				virtual any_text_iterator erase(const any_text_iterator &first, const any_text_iterator &last) = 0;
		};
	}
}

#endif
