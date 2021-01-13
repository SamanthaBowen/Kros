#include "HoldButton.hpp"

#include "Kros/XrUi/Sources/ThemeDefaultSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

HoldButton::HoldButton() :
	HoldButton("Unnamed Hold Button")
{
}

HoldButton::HoldButton(utf8 name) :
	HoldButton(move(name), make_shared<StorageSource<bool>>(false))
{
}

HoldButton::HoldButton(utf8 name, shared_ptr<Source<bool>> source) :
	WrapperFeature(move(name), move(source)),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed))
{
	SetValue(false);

	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(true);
				SetValue(true);
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(false);
				SetValue(false);
			}
		);
	
	mStylePressedSwitch.Set(false);
}

Widget *HoldButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void HoldButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void HoldButton::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}
