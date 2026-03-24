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

#include "ColoraSpec.hpp"

#include "Groups/ColorStyle.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;

Colora ColoraSpecReferenceComputation::Compute
(
	optional<reference_wrapper<const ColorStyle>> colorStyle,
	optional<reference_wrapper<const Colora>> parent
) const
{
	Colora colora;

	switch (mReference)
	{
		case Inherit:
			colora = parent.value();
			break;
		case Foreground:
			if (colorStyle)
				colora = colorStyle.value().get().Color;
			else
				throw logic_error("Foreground Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Background:
			if (colorStyle)
				colora = colorStyle.value().get().BackgroundColor;
			else
				throw logic_error("Background Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Accent:
			if (colorStyle)
				colora = colorStyle.value().get().AccentColor;
			else
				throw logic_error("Accent Color can not be referenced before ColorStyle is fully defined.");
			break;
		case Text:
			if (colorStyle)
				colora = colorStyle.value().get().TextColor;
			else
				throw logic_error("Text Color can not be referenced before ColorStyle is fully defined.");
			break;
	}

	colora.Red *= mColorMultiplier;
	colora.Green *= mColorMultiplier;
	colora.Blue *= mColorMultiplier;
	colora.Alpha *= mAlphaMultiplier;

	return colora.Blend(mBlendOver);
}
