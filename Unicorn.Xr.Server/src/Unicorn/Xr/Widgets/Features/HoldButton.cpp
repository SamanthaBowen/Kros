#include "HoldButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

HoldButton::HoldButton() :
	HoldButton("Unnamed Hold Button")
{
}

HoldButton::HoldButton(const utf8 &name) :
	HoldButton
	(
		name,
		static_pointer_cast<Source<bool>>
		(
			make_shared<StorageSource<bool>>(false)
		)
	)
{
}

HoldButton::HoldButton(const utf8 &name, const shared_ptr<Source<bool>> &source) :
	WrapperFeature(name, source)
{
	SetValue(false);

	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mInnerWidget->SetIsHighlighted(true);
				SetValue(true);
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mInnerWidget->SetIsHighlighted(false);
				SetValue(false);
			}
		);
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

void HoldButton::HandleThemeChanged()
{
	mInnerWidget->SetMaxTravel(GetTheme()->GetButtonMaxTravel());
}
