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

#ifndef Kros_Aux_Media_MessageFormat_hpp
#define Kros_Aux_Media_MessageFormat_hpp

#include <Kros/Utils/cloneable.hpp>
#include <Kros/Utils/equatable.hpp>

#include "Element.hpp"

namespace Kros::Aux::Media
{
	//! \brief Base class of description of Message contents.
	class MessageFormat :
		public Utils::cloneable<MessageFormat>,
		public Utils::equatable<MessageFormat>
	{
		public:
			virtual Element GetElement() const = 0;
	};

	namespace detail
	{
		template <typename TMessage>
		class MessageFormat_ :
			public MessageFormat
		{
			public:
				virtual Element GetElement() const override final;
		};

		template <typename TMessage>
		inline Element MessageFormat_<TMessage>::GetElement() const
		{
			return TMessage::Element;
		}
	}
}

namespace std
{
	template <>
	struct hash<Kros::Aux::Media::MessageFormat>
	{
		std::size_t operator()(const Kros::Aux::Media::MessageFormat &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
