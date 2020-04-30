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

shared_ptr<Source<Length>> HoldButton::CreateDefaultTravelSource()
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
	mTravelSource(CreateDefaultTravelSource())
{
	mTravelChangedConnection =
		mTravelSource.AddValueChangedHandler
		(
			[this](const auto, const auto newTravel)
			{
				mInnerWidget->SetTravel(*newTravel);
				mInnerWidget->SetMaxTravel(*newTravel);
			}
		);
	mInnerWidget->SetMaxTravel(mTravelSource.GetValue());
	mInnerWidget->SetTravel(mTravelSource.GetValue());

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

/*
shared_ptr<Source<Length>> HoldButton::GetTravelSource() const
{
	return mTravelSource.GetInnerSource();
}

void HoldButton::SetTravelSource(shared_ptr<Source<Length>> source)
{
	mTravelSource.SetInnerSource(move(source));
}

void HoldButton::ResetTravelSource()
{
	SetTravelSource(CreateDefaultTravelSource());
}

Length HoldButton::GetTravel() const
{
	return mTravelSource.GetValue();
}

void HoldButton::SetTravel(Length travel)
{
	mTravelSource.SetValue(travel);
}
*/

void HoldButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle
	(
		StyleBlock
		{
			ColorStyleSpec(newStyle.Colors),
			ModelStyleSpec(newStyle.Model)
		}
	);
}
