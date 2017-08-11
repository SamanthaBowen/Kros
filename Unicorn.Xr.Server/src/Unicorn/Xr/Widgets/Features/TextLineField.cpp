#include "TextLineField.hpp"

#include <limits>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;

TextLineField::TextLineField() :
	TextLineField("Unnamed Text Line Field")
{
}

TextLineField::TextLineField(const utf8 &name) :
	TextLineField(name, u8"Unicorn XR ÿΔא")
{
}

TextLineField::TextLineField(const utf8 &name, const shared_ptr<Source<utf8>> &source) :
	TextField(name, source)
{
	mOgreText->SetMultiline(false);
}

TextLineField::TextLineField(const utf8 &name, const utf8 &value) :
	TextLineField(name, static_pointer_cast<Source<utf8>>(make_shared<StorageSource<utf8>>(value)))
{
}

void TextLineField::MoveCaret(const shared_ptr<TextCaret> &caret, ContentDirection direction, TextCaret::Unit unit)
{
	switch (direction.Axis)
	{
		case ContentAxis::LogicalPrimary:
			switch (unit)
			{
				case TextCaret::Unit::Character:
					break;
				case TextCaret::Unit::Page:
					throw logic_error("Not yet implemented. Sorry!");
					break;
				case TextCaret::Unit::Document:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							caret->MoveTo(Begin());
							return;
						case ContentLinearDirection::Increasing:
							caret->MoveTo(End());
							return;
						case ContentLinearDirection::Auto:
							break;
					}
					break;
			}
			break;
		case ContentAxis::LogicalSecondary:
			switch (unit)
			{
				case TextCaret::Unit::Character:
					switch (direction.LinearDirection)
					{
						case ContentLinearDirection::Decreasing:
							caret->MoveTo(Begin());
							return;
						case ContentLinearDirection::Increasing:
							caret->MoveTo(End());
							return;
						case ContentLinearDirection::Auto:
							break;
					}
					break;
				case TextCaret::Unit::Page:
					throw logic_error("Not yet implemented. Sorry!");
				case TextCaret::Unit::Document:
					break;
			}
			break;
		case ContentAxis::X:
		case ContentAxis::Y:
			{
				const auto flow = GetTextDirectionAt(caret->GetTextPosition());
				MoveCaret(caret, direction.GetLogicalDirection(flow), unit);
				return;
			}
			break;
		case ContentAxis::LogicalTertiary:
		case ContentAxis::Z:
			break;
	}

	TextField::MoveCaret(caret, direction, unit);
}

void TextLineField::HandleFlowChanged(const ContentFlow &oldFlow, const ContentFlow &newFlow)
{
	switch (GetFlow().Orientation)
	{
		case ContentOrientation::Horizontal:
			SetMaximumSize(numeric_limits<double>::infinity(), Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), numeric_limits<double>::infinity(), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Auto:
			// TODO: Assert fail.
			break;
	}
}

void TextLineField::HandlePreferredSizeChanged(const vec<double, 3> &oldPreferredSize, const vec<double, 3> &newPreferredSize)
{
	switch (GetFlow().Orientation)
	{
		case ContentOrientation::Horizontal:
			SetMaximumSize(numeric_limits<double>::infinity(), Y(GetPreferredSize()), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Vertical:
			SetMaximumSize(X(GetPreferredSize()), numeric_limits<double>::infinity(), Z(GetMaximumSize()));
			break;
		case ContentOrientation::Auto:
			// TODO: Assert fail.
			break;
	}
}
