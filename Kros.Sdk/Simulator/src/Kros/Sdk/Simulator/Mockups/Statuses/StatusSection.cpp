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

#include "StatusSection.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::Sdk::Simulator::Mockups::Statuses;

StatusSection::StatusSection(utf8 name, const Color &color) :
	Section(move(name))
{
	SetSpecifiedStyle
	(
		StyleSpec
		{
			{ StyleTag::Accent },
			StyleBlock
			{
				ColorStyleSpec
				{
					ColoraSpec::Unspecified,	// Foreground
					//ColoraSpec::Unspecified,	// Background
					color,						// Background	// HACK: For some reason, it won't correctly use accent color, probably because it's using the parent's accent color.
					color						// Accent
				}
			}
		}
	);
}
