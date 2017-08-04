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
