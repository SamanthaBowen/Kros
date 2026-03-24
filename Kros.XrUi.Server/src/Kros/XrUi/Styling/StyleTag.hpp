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

#ifndef Kros_XrUi_Styling_StyleTag_hpp
#define Kros_XrUi_Styling_StyleTag_hpp

#include <string>

namespace Kros::XrUi::Styling
{
	/*!
		\brief A tag attached to and removed from a StylableEntity manually.

		This is analogous to CSS's class.
	*/
	enum class StyleTag
	{
		// Standard Analogs
		Header1,
		// Other
		Accent,
	};
	
	inline std::string to_string(StyleTag tag)
	{
		switch (tag)
		{
			case StyleTag::Header1:
				return "header-1";
			case StyleTag::Accent:
				return "accent";
		}
	}
}

#endif
