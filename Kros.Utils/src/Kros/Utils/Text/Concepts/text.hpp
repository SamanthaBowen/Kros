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

#ifndef Kros_Utils_Text_Concepts_text_hpp
#define Kros_Utils_Text_Concepts_text_hpp

#include <boost/type_erasure/any_cast.hpp>
#include <boost/type_erasure/concept_interface.hpp>
#include <boost/type_erasure/operators.hpp>

#include "text_iterator.hpp"
#include "Kros/Utils/Text/segment_type.hpp"
#include "Kros/Utils/Text/utf.hpp"

namespace Kros::Utils::Text::Concepts
{
	template <typename Object, typename Target>
	struct const_implicitly_convertible
	{
		static Target apply(const Object &self) { return self; }
	};

	template <typename Text>
	struct has_length
	{
		static size_t apply(const Text &self, segment_type segmentType) { return self.length(segmentType); }
	};

	template <typename Text, typename TextIter>
	struct has_begin
	{
		static TextIter apply(const Text &self);
	};

	template <typename Text, typename TextIter>
	struct has_end
	{
		static TextIter apply(const Text &self);
	};

	template <typename Text, typename TextIter>
	struct has_insert
	{
		static TextIter apply(Text &self, const any_text_iterator &itr, const Text &text);
	};

	template <typename Text, typename TextIter>
	struct has_erase
	{
		static TextIter apply(Text &self, const any_text_iterator &first, const any_text_iterator &last);
	};

	template <typename Text = boost::type_erasure::_self, typename TextIter>
	struct text :
		boost::mpl::vector
		<
			boost::type_erasure::copy_constructible<Text>,
			const_implicitly_convertible<Text, utf8>,
			const_implicitly_convertible<Text, utf32>,
			has_length<Text>,
			has_begin<Text, TextIter>,
			has_end<Text, TextIter>,
			has_insert<Text, TextIter>,
			has_erase<Text, TextIter>
		>
	{};
}

namespace boost::type_erasure
{
	template <typename Object, typename Target, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::const_implicitly_convertible<Object, Target>, Base, Object> :
		Base
	{
		operator typename as_param<Base, Target>::type() const;
	};

	template <typename Text, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_length<Text>, Base, Text> :
		Base
	{
		size_t length(Kros::Utils::Text::segment_type segmentType) const;
	};

	template <typename Text, typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_begin<Text, TextIter>, Base, Text> :
		Base
	{
		as_param<Base, TextIter>::type begin() const;
	};

	template <typename Text, typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_end<Text, TextIter>, Base, Text> :
		Base
	{
		as_param<Base, TextIter>::type end() const;
	};

	template <typename Text, typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_insert<Text, TextIter>, Base, Text> :
		Base
	{
		as_param<Base, TextIter>::type insert(const Kros::Utils::Text::any_text_iterator &itr, const typename as_param<Base, Text>::type &text) const;
	};

	template <typename Text, typename TextIter, typename Base>
	struct concept_interface<Kros::Utils::Text::Concepts::has_erase<Text, TextIter>, Base, Text> :
		Base
	{
		as_param<Base, TextIter>::type erase(const Kros::Utils::Text::any_text_iterator &first, const Kros::Utils::Text::any_text_iterator &last) const;
	};
}

template <typename Text, typename TextIter>
TextIter Kros::Utils::Text::Concepts::has_begin<Text>::apply(const Text &self)
{
	return self.begin();
}

template <typename Text, typename TextIter>
TextIter Kros::Utils::Text::Concepts::has_end<Text>::apply(const Text &self)
{
	return self.end();
}

template <typename Text, typename TextIter>
TextIter Kros::Utils::Text::Concepts::has_insert<Text>::apply(Text &self, const any_text_iterator &itr, const Text &text)
{
	return self.insert(boost::type_erasure::any_cast<typename Text::text_iterator>(itr), text);
}

template <typename Text>
Kros::Utils::Text::any_text_iterator Kros::Utils::Text::Concepts::has_erase<Text>::apply(Text &self, const any_text_iterator &first, const any_text_iterator &last)
{
	return
		self.erase
		(
			boost::type_erasure::any_cast<typename Text::text_iterator>(first),
			boost::type_erasure::any_cast<typename Text::text_iterator>(last)
		);
}

template <typename Object, typename Target, typename Base>
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::const_implicitly_convertible<Object, Target>, Base, Object>::
	operator typename as_param<Base, Target>::type() const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::const_implicitly_convertible<Object, Target>(), *this);
}

template <typename Text, typename Base>
size_t boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_length<Text>, Base, Text>::
	length(Kros::Utils::Text::segment_type segmentType) const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::has_length<Text>(), *this, segmentType);
}

template <typename Text, typename Base>
Kros::Utils::Text::any_text_iterator
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_begin<Text>, Base, Text>::begin() const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::has_begin<Text>(), *this);
}

template <typename Text, typename Base>
Kros::Utils::Text::any_text_iterator
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_end<Text>, Base, Text>::
	end() const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::has_end<Text>(), *this);
}

template <typename Text, typename Base>
Kros::Utils::Text::any_text_iterator
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_insert<Text>, Base, Text>::
	insert(const Kros::Utils::Text::any_text_iterator &itr, const typename boost::type_erasure::as_param<Base, Text>::type &text) const
{
	return call(Kros::Utils::Text::Concepts::has_insert<Text>(), *this, itr, text);
}

template <typename Text, typename Base>
Kros::Utils::Text::any_text_iterator
boost::type_erasure::concept_interface<Kros::Utils::Text::Concepts::has_erase<Text>, Base, Text>::
	erase(const Kros::Utils::Text::any_text_iterator &first, const Kros::Utils::Text::any_text_iterator &last) const
{
	return boost::type_erasure::call(Kros::Utils::Text::Concepts::has_erase<Text>(), *this, first, last);
}

#endif
