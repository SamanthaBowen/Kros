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

#include "TextLineField.hpp"

#include <limits>

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

TextLineField::TextLineField() :
	TextLineField("Unnamed Text Line Field")
{
}

TextLineField::TextLineField(const utf8 &name) :
	TextLineField(name, "")
{
}

TextLineField::TextLineField(const utf8 &name, const utf8 &value) :
	TextLineField(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

TextLineField::TextLineField(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	TextField(name, source, false)
{
	// TODO: Update visibility based on Text Flow Orientation.
	mBracket10->SetSpecifiedIsPresented(false);
	mBracket11->SetSpecifiedIsPresented(false);
}

any_text_iterator TextLineField::GetOffsetTextPosition
(
	const any_text_iterator &textPosition,
	Layout::Direction direction, TextUnit unit
)
{
	switch (direction.Axis)
	{
		case Layout::Axis::LogicalPrimary:
			switch (unit)
			{
				case TextUnit::Character:
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
					break;
				case TextUnit::Document:
					switch (direction.LinearDirection)
					{
						case Layout::LinearDirection::Decreasing:
							return GetBeginTextPosition();
						case Layout::LinearDirection::Increasing:
							return GetEndTextPosition();
						case Layout::LinearDirection::Auto:
							break;
					}
					break;
			}
			break;
		case Layout::Axis::LogicalSecondary:
			switch (unit)
			{
				case TextUnit::Character:
					switch (direction.LinearDirection)
					{
						case Layout::LinearDirection::Decreasing:
							return GetBeginTextPosition();
						case Layout::LinearDirection::Increasing:
							return GetEndTextPosition();
						case Layout::LinearDirection::Auto:
							break;
					}
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case TextUnit::Document:
					break;
			}
			break;
		case Layout::Axis::X:
		case Layout::Axis::Y:
			{
				const auto flow = GetTextDirectionAt(textPosition);
				return GetOffsetTextPosition(textPosition, direction.GetLogicalDirection(flow), unit);
			}
			break;
		case Layout::Axis::LogicalTertiary:
		case Layout::Axis::Z:
			break;
	}

	return TextField::GetOffsetTextPosition(textPosition, direction, unit);
}

void TextLineField::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	TextField::HandleEffectiveStyleChanged(oldStyle, newStyle);
	
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetEffectiveFlow().Orientation)
	{
		case Orientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case Orientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
	}
}

void TextLineField::HandlePreferredSizeChanged(const Size &oldPreferredSize, const Size &newPreferredSize)
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetEffectiveFlow().Orientation)
	{
		case Orientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case Orientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
	}
}
