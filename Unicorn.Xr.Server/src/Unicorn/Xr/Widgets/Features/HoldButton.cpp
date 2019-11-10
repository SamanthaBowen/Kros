#include "HoldButton.hpp"

#include "Unicorn/Xr/Sources/ThemeDefaultSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

shared_ptr<Source<Length>> HoldButton::CreateDefaultMaxTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonMaxTravel
		);
}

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
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed)),
	mMaxTravelSource(CreateDefaultMaxTravelSource())
{
	mMaxTravelChangedConnection =
		mMaxTravelSource.AddValueChangedHandler
		(
			[this](const auto, const auto newMaxTravel)
			{
				mInnerWidget->SetCurrentMaxTravel(*newMaxTravel);
				mInnerWidget->SetMaxMaxTravel(*newMaxTravel);
			}
		);
	mInnerWidget->SetMaxMaxTravel(mMaxTravelSource.GetValue());
	mInnerWidget->SetCurrentMaxTravel(mMaxTravelSource.GetValue());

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

shared_ptr<Source<Length>> HoldButton::GetMaxTravelSource() const
{
	return mMaxTravelSource.GetInnerSource();
}

void HoldButton::SetMaxTravelSource(shared_ptr<Source<Length>> source)
{
	mMaxTravelSource.SetInnerSource(move(source));
}

void HoldButton::ResetMaxTravelSource()
{
	SetMaxTravelSource(CreateDefaultMaxTravelSource());
}

Length HoldButton::GetMaxTravel() const
{
	return mMaxTravelSource.GetValue();
}

void HoldButton::SetMaxTravel(Length maxTravel)
{
	mMaxTravelSource.SetValue(maxTravel);
}

void HoldButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle(StyleBlock { ColorStyleSpec(newStyle.Colors), ModelStyleSpec(newStyle.Model) });
}
