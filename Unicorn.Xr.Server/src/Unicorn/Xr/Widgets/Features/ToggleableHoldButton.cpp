#include "ToggleableHoldButton.hpp"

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

shared_ptr<Source<Length>> ToggleableHoldButton::CreateDefaultUntoggledMaxTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonMaxTravel
		);
}

shared_ptr<Source<Length>> ToggleableHoldButton::CreateDefaultToggledMaxTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonToggledMaxTravel
		);
}

ToggleableHoldButton::ToggleableHoldButton() :
	ToggleableHoldButton("Toggleable Hold Button")
{
}

ToggleableHoldButton::ToggleableHoldButton(utf8 name) :
	ToggleableHoldButton(move(name), make_shared<StorageSource<bool>>(false))
{
}

ToggleableHoldButton::ToggleableHoldButton(utf8 name, shared_ptr<Source<bool>> source) :
	WrapperFeature(move(name), move(source)),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed)),
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled)),
	mIsToggledSource(make_shared<StorageSource<bool>>(false)),
	mUntoggledMaxTravelSource(CreateDefaultUntoggledMaxTravelSource()),
	mToggledMaxTravelSource(CreateDefaultToggledMaxTravelSource())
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

	mIsToggledSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			HandleIsToggledChanged(o, n);
		}
	);

	mUntoggledMaxTravelSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			mInnerWidget->SetMaxMaxTravel(GetMaxMaxTravel());
			UpdateMaxTravel();
		}
	);

	mToggledMaxTravelSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			mInnerWidget->SetMaxMaxTravel(GetMaxMaxTravel());
			UpdateMaxTravel();
		}
	);

	mInnerWidget->SetMaxMaxTravel(GetMaxMaxTravel());
	UpdateMaxTravel();
	
	mStylePressedSwitch.Set(false);
	mStyleToggledSwitch.Set(TryGetIsToggled().value_or(false) ? 0b10 : 0b01);
}

Widget *ToggleableHoldButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void ToggleableHoldButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void ToggleableHoldButton::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

optional<bool> ToggleableHoldButton::TryGetIsToggled() const
{
	return mIsToggledSource.TryGetValue();
}

bool ToggleableHoldButton::GetIsToggled() const
{
	return mIsToggledSource.GetValue();
}

void ToggleableHoldButton::SetIsToggled(bool isToggled)
{
	mIsToggledSource.SetValue(isToggled);
}

shared_ptr<Source<bool>> ToggleableHoldButton::GetIsToggledSource()
{
	return mIsToggledSource.GetInnerSource();
}

void ToggleableHoldButton::SetIsToggledSource(shared_ptr<Source<bool>> source)
{
	mIsToggledSource.SetInnerSource(move(source));
}

Length ToggleableHoldButton::GetUntoggledMaxTravel() const
{
	return mUntoggledMaxTravelSource.GetValue();
}

void ToggleableHoldButton::SetUntoggledMaxTravel(Length untoggledMaxTravel)
{
	mUntoggledMaxTravelSource.SetValue(untoggledMaxTravel);
}

Length ToggleableHoldButton::GetToggledMaxTravel() const
{
	return mToggledMaxTravelSource.GetValue();
}

void ToggleableHoldButton::SetToggledMaxTravel(Length toggledMaxTravel)
{
	mToggledMaxTravelSource.SetValue(toggledMaxTravel);
}

Length ToggleableHoldButton::GetMaxMaxTravel() const
{
	return max(GetUntoggledMaxTravel(), GetToggledMaxTravel());
}

void ToggleableHoldButton::HandleIsToggledChanged(optional<bool> oldValue, optional<bool> newValue)
{
	if (newValue.value_or(false))
	{
		// Toggled

		mStyleToggledSwitch.Set(0b10);
		mInnerWidget->SetCurrentMaxTravel(GetToggledMaxTravel());
	}
	else
	{
		// Untoggled or Noread

		mStyleToggledSwitch.Set(0b01);
		mInnerWidget->SetCurrentMaxTravel(GetUntoggledMaxTravel());
	}
}

void ToggleableHoldButton::UpdateMaxTravel()
{
	if (TryGetIsToggled().value_or(false))
	{
		// Toggled
		mInnerWidget->SetCurrentMaxTravel(GetToggledMaxTravel());
	}
	else
	{
		// Untoggled or Noread
		mInnerWidget->SetCurrentMaxTravel(GetUntoggledMaxTravel());
	}
}

void ToggleableHoldButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle(StyleBlock { ColorStyleSpec(newStyle.Colors), ModelStyleSpec(newStyle.Model) });
}
