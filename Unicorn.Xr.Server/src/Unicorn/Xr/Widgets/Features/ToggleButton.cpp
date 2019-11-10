#include "ToggleButton.hpp"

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

shared_ptr<Source<Length>> ToggleButton::CreateDefaultUntoggledMaxTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonMaxTravel
		);
}

shared_ptr<Source<Length>> ToggleButton::CreateDefaultToggledMaxTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonToggledMaxTravel
		);
}

// TODO: Disable block-move when read-only.
// TODO: Give obvious indication of being block-move disabled when read-only.
// TODO: Super disable when noread and nowrite.
// TODO: Give obvious indication of being super disabled when reading and writing does not work.

ToggleButton::ToggleButton() :
	ToggleButton("Toggle Button")
{
}

ToggleButton::ToggleButton(utf8 name) :
	ToggleButton(move(name), false)
{
}

ToggleButton::ToggleButton(utf8 name, shared_ptr<Source<bool>> source) :
	WrapperFeature(move(name), move(source)),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed)),
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled)),
	mUntoggledMaxTravelSource(CreateDefaultUntoggledMaxTravelSource()),
	mToggledMaxTravelSource(CreateDefaultToggledMaxTravelSource())
{
	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(true);
				SetValue(!GetValue());
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(false);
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
	mStyleToggledSwitch.Set(TryGetValue().value_or(false) ? 0b10 : 0b01);
}

ToggleButton::ToggleButton(utf8 name, bool value) :
	ToggleButton
	(
		move(name),
		static_pointer_cast<Source<bool>>
		(
			make_shared<StorageSource<bool>>(value)
		)
	)
{
}

Widget *ToggleButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void ToggleButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void ToggleButton::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

Length ToggleButton::GetUntoggledMaxTravel() const
{
	return mUntoggledMaxTravelSource.GetValue();
}

void ToggleButton::SetUntoggledMaxTravel(Length untoggledMaxTravel)
{
	mUntoggledMaxTravelSource.SetValue(untoggledMaxTravel);
}

Length ToggleButton::GetToggledMaxTravel() const
{
	return mToggledMaxTravelSource.GetValue();
}

void ToggleButton::SetToggledMaxTravel(Length toggledMaxTravel)
{
	mToggledMaxTravelSource.SetValue(toggledMaxTravel);
}

Length ToggleButton::GetMaxMaxTravel() const
{
	return max(GetUntoggledMaxTravel(), GetToggledMaxTravel());
}

void ToggleButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled

			mStyleToggledSwitch.Set(0b10);
			mInnerWidget->SetCurrentMaxTravel(GetToggledMaxTravel());
		}
		else
		{
			// Untoggled

			mStyleToggledSwitch.Set(0b01);
			mInnerWidget->SetCurrentMaxTravel(GetUntoggledMaxTravel());
		}
	}
	else
	{
		// Noread

		mStyleToggledSwitch.Set(0b01);
		mInnerWidget->SetCurrentMaxTravel((GetUntoggledMaxTravel() + GetToggledMaxTravel())/2);
	}
}

void ToggleButton::UpdateMaxTravel()
{
	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled
			mInnerWidget->SetCurrentMaxTravel(GetToggledMaxTravel());
		}
		else
		{
			// Untoggled
			mInnerWidget->SetCurrentMaxTravel(GetUntoggledMaxTravel());
		}
	}
	else
	{
		// Noread
		mInnerWidget->SetCurrentMaxTravel((GetUntoggledMaxTravel() + GetToggledMaxTravel())/2);
	}
}

void ToggleButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle(StyleBlock { ColorStyleSpec(newStyle.Colors), ModelStyleSpec(newStyle.Model) });
}
