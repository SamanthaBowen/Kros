#include "TextLineField.hpp"

#include <limits>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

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
	TextField(name, source)
{
	// TODO: Update visibility based on Text Flow Orientation.
	mBracket10->SetSpecifiedVisible(false);
	mBracket11->SetSpecifiedVisible(false);
	
	GetOgreText()->SetMultiline(false);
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

void TextLineField::HandleLayoutFlowChanged(const Layout::Flow &oldFlow, const Layout::Flow &newFlow)
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetLayoutFlow().Orientation)
	{
		case Layout::Orientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case Layout::Orientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
		case Layout::Orientation::Auto:
			// TODO: Assert fail.
			break;
	}
}

void TextLineField::HandlePreferredSizeChanged(const Size &oldPreferredSize, const Size &newPreferredSize)
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetLayoutFlow().Orientation)
	{
		case Layout::Orientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case Layout::Orientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
		case Layout::Orientation::Auto:
			// TODO: Assert fail.
			break;
	}
}
