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

#ifndef Kros_Utils_Text_detail_any_text_iterator_impl_hpp
#define Kros_Utils_Text_detail_any_text_iterator_impl_hpp

#include "Kros/Utils/cloneable.hpp"
#include "Kros/Utils/equatable.hpp"
#include "Kros/Utils/Text/any_text.hpp"
#include "Kros/Utils/Text/segment_type.hpp"

namespace Kros::Utils::Text::detail
{
	class any_text_iterator_impl :
		public cloneable<any_text_iterator_impl>, public equatable<any_text_iterator_impl>
	{
		public:
			virtual ~any_text_iterator_impl() = default;

			virtual bool operator <(const any_text_iterator_impl &rhs) const = 0;
			virtual bool operator <=(const any_text_iterator_impl &rhs) const = 0;

			virtual char32_t get_codepoint() const = 0;
			virtual any_text get_character() const = 0;
			virtual any_text get_line() const = 0;

			virtual void offset(segment_type type, ssize_t amount) = 0;
			virtual void align(segment_type type) = 0;

			virtual size_t get_codeunit_index() const = 0;
			virtual size_t get_codepoint_index() const = 0;
			virtual size_t get_character_index() const = 0;
			virtual size_t get_line_index() const = 0;
			virtual size_t get_linechar_index() const = 0;
	};
}

#endif
