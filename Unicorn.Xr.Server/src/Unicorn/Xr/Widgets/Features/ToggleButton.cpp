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

shared_ptr<Source<Length>> ToggleButton::CreateDefaultUntoggledTravelSource()
{
	return
		make_shared<ThemeDefaultSource<Length>>
		(
			this,
			&Theme::GetButtonMaxTravel
		);
}

shared_ptr<Source<Length>> ToggleButton::CreateDefaultToggledTravelSource()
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
	mUntoggledTravelSource(CreateDefaultUntoggledTravelSource()),
	mToggledTravelSource(CreateDefaultToggledTravelSource())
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

	mUntoggledTravelSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			UpdateTravel();
		}
	);

	mToggledTravelSource.AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			UpdateTravel();
		}
	);

	UpdateTravel();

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

Length ToggleButton::GetUntoggledTravel() const
{
	return mUntoggledTravelSource.GetValue();
}

/*
void ToggleButton::SetUntoggledTravel(Length untoggledTravel)
{
	mUntoggledTravelSource.SetValue(untoggledTravel);
}
*/

Length ToggleButton::GetToggledTravel() const
{
	return mToggledTravelSource.GetValue();
}

/*
void ToggleButton::SetToggledTravel(Length toggledTravel)
{
	mToggledTravelSource.SetValue(toggledTravel);
}
*/

Length ToggleButton::GetMaxTravel() const
{
	return max(GetUntoggledTravel(), GetToggledTravel());
}

void ToggleButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled

			mStyleToggledSwitch.Set(0b10);
			mInnerWidget->SetTravel(GetToggledTravel());
		}
		else
		{
			// Untoggled

			mStyleToggledSwitch.Set(0b01);
			mInnerWidget->SetTravel(GetUntoggledTravel());
		}
	}
	else
	{
		// Noread

		mStyleToggledSwitch.Set(0b01);
		mInnerWidget->SetTravel((GetUntoggledTravel() + GetToggledTravel())/2);
	}
}

void ToggleButton::UpdateTravel()
{
	mInnerWidget->SetMaxTravel(GetMaxTravel());

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled
			mInnerWidget->SetTravel(GetToggledTravel());
		}
		else
		{
			// Untoggled
			mInnerWidget->SetTravel(GetUntoggledTravel());
		}
	}
	else
	{
		// Noread
		mInnerWidget->SetTravel((GetUntoggledTravel() + GetToggledTravel())/2);
	}
}

void ToggleButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle(StyleBlock { ColorStyleSpec(newStyle.Colors), ModelStyleSpec(newStyle.Model) });
}
