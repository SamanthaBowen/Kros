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

#ifndef Kros_XrUi_Styling_detail_StyleKeyMask_hpp
#define Kros_XrUi_Styling_detail_StyleKeyMask_hpp

#include <unordered_set>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "../StyleTag.hpp"
#include "../StylePseudoTag.hpp"

namespace Kros::XrUi::Styling::detail
{
	struct SimpleStyleKeyMask
	{
		std::unordered_set<StyleTag> Tags;
		Utils::enum_set<StylePseudoTag> PseudoTags;

		SimpleStyleKeyMask &operator |=(const SimpleStyleKeyMask &rhs);
	};

	struct StyleKeyMask
	{
		SimpleStyleKeyMask Simple;
		Utils::value_ptr<StyleKeyMask> DirectParent;

		StyleKeyMask &operator |=(const StyleKeyMask &rhs);
	};

	inline SimpleStyleKeyMask &SimpleStyleKeyMask::operator |=(const SimpleStyleKeyMask &rhs)
	{
		Tags.insert(rhs.Tags.begin(), rhs.Tags.end());
		PseudoTags.insert(rhs.PseudoTags.begin(), rhs.PseudoTags.end());

		return *this;
	}

	inline StyleKeyMask &StyleKeyMask::operator |=(const StyleKeyMask &rhs)
	{
		Simple |= rhs.Simple;

		if (rhs.DirectParent)
		{
			if (DirectParent)
				*DirectParent |= *rhs.DirectParent;
			else
				DirectParent = rhs.DirectParent;
		}

		return *this;
	}
}

#endif
