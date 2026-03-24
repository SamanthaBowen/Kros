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

#ifndef Kros_Utils_Text_Concepts_text_iterator_hpp
#define Kros_Utils_Text_Concepts_text_iterator_hpp

#include <boost/type_erasure/concept_interface.hpp>
#include <boost/type_erasure/operators.hpp>

#include "Kros/Utils/Text/segment_type.hpp"

namespace Kros::Utils::Text::Concepts
{
	template <typename Text>
	struct text;

	template <typename TextIter>
	struct has_get_codepoint
	{
		static char32_t apply(const TextIter &iter) { return iter.get_codepoint(); }
	};

	template <typename TextIter, typename Text>
	struct has_get_character
	{
		static Text apply(const TextIter &iter);
	};

	template <typename TextIter>
	struct has_offset
	{
		static TextIter &apply(TextIter &iter, segment_type segmentType, size_t amount) { return iter.offset(segmentType, amount); }
	};

	template <typename TextIter>
	struct has_get_codeunit_index
	{
		static size_t apply(const TextIter &iter) { return iter.get_codeunit_index(); }
	};

	template <typename TextIter>
	struct has_get_codepoint_index
	{
		static size_t apply(const TextIter &iter) { return iter.get_codepoint_index(); }
	};

	template <typename TextIter>
	struct has_get_character_index
	{
		static size_t apply(const TextIter &iter) { return iter.get_character_index(); }
	};

	template <typename TextIter>
	struct has_get_line_index
	{
		static size_t apply(const TextIter &iter) { return iter.get_line_index(); }
	};

	template <typename TextIter>
	struct has_get_linechar_index
	{
		static size_t apply(const TextIter &iter) { return iter.get_linechar_index(); }
	};

	template <typename TextIter, typename Text>
	struct text_iterator :
		boost::mpl::vector
		<
			boost::type_erasure::copy_constructible<TextIter>,
			boost::type_erasure::equality_comparable<TextIter>,
			has_get_codepoint<TextIter>,
			has_get_character<TextIter, Text>,
			has_offset<TextIter>,
			has_get_codeunit_index<TextIter>,
			has_get_codepoint_index<TextIter>,
			has_get_character_index<TextIter>,
			has_get_line_index<TextIter>,
			has_get_linechar_index<TextIter>
		>
	{};
}

namespace boost::type_erasure
{
	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_codepoint<TextIter>, Base, TextIter> :
		Base
	{
		char32_t get_codepoint() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_codepoint<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Text, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_character<TextIter, Text>, Base, TextIter> :
		Base
	{
		typename as_param<Base, Text>::type get_character() const;
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_offset<TextIter>, Base, TextIter> :
		Base
	{
		typename as_param<Base, TextIter>::type offset(Kros::Utils::Text::segment_type segmentType, size_t amount)
		{
			return call(Kros::Utils::Text::Concepts::has_offset<TextIter>(), *this, segmentType, amount);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_codeunit_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_codeunit_index() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_codeunit_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_codepoint_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_codepoint_index() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_codepoint_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_character_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_character_index() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_character_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_line_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_line_index() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_line_index<TextIter>(), *this);
		}
	};

	template <typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_get_linechar_index<TextIter>, Base, TextIter> :
		Base
	{
		size_t get_linechar_index() const
		{
			return call(Kros::Utils::Text::Concepts::has_get_linechar_index<TextIter>(), *this);
		}
	};
}

#include "text.hpp"

template <typename TextIter, typename Text>
Text Kros::Utils::Text::Concepts::has_get_character<TextIter, Text>::apply(const TextIter &iter)
{
	return iter.get_character();
}

template <typename TextIter, typename Text, typename Base>
typename boost::type_erasure::as_param<Base, Text>::type
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_get_character<TextIter, Text>, Base, TextIter>::
	get_character() const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::has_get_character<TextIter, Text>(), *this);
}

#endif
