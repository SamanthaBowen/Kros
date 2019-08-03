#include "TextLineField.hpp"

#include <limits>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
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
	GetOgreText()->SetMultiline(false);
}

any_text_iterator TextLineField::GetOffsetTextPosition
(
	const any_text_iterator &textPosition,
	ContentDirection direction, TextUnit unit
)
{
	switch (direction.Axis)
	{
		case ContentAxis::LogicalPrimary:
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
						case ContentLinearDirection::Decreasing:
							return GetBeginTextPosition();
						case ContentLinearDirection::Increasing:
							return GetEndTextPosition();
						case ContentLinearDirection::Auto:
							break;
					}
					break;
			}
			break;
		case ContentAxis::LogicalSecondary:
			switch (unit)
			{
				case TextUnit::Character:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							return GetBeginTextPosition();
						case ContentLinearDirection::Increasing:
							return GetEndTextPosition();
						case ContentLinearDirection::Auto:
							break;
					}
					break;
				case TextUnit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case TextUnit::Document:
					break;
			}
			break;
		case ContentAxis::X:
		case ContentAxis::Y:
			{
				const auto flow = GetTextDirectionAt(textPosition);
				return GetOffsetTextPosition(textPosition, direction.GetLogicalDirection(flow), unit);
			}
			break;
		case ContentAxis::LogicalTertiary:
		case ContentAxis::Z:
			break;
	}

	return TextField::GetOffsetTextPosition(textPosition, direction, unit);
}

void TextLineField::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetFlow().Orientation)
	{
		case ContentOrientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
		case ContentOrientation::Auto:
			// TODO: Assert fail.
			break;
	}
}

void TextLineField::HandlePreferredSizeChanged(const Size &oldPreferredSize, const Size &newPreferredSize)
{
	constexpr auto infLength = Length::from_value(numeric_limits<double>::infinity());

	switch (GetFlow().Orientation)
	{
		case ContentOrientation::Horizontal:
			SetMaximumSize(infLength, Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), infLength, Z(GetMaximumSize()));
			break;
		case ContentOrientation::Auto:
			// TODO: Assert fail.
			break;
	}
}
