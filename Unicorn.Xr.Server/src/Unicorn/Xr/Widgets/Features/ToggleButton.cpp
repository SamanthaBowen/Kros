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
	mStyleToggledSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Untoggled, StylePseudoTag::Toggled))
{
	/*
		TODO: This should be able to update "toggle" state even if the Source does not provie a value changed event.
		Since if we SetValue, the value has probably changed and can be verified with GetValue.
	*/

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

ToggleButton::ToggleButton(utf8 name, shared_ptr<Sources::Source<bool>> source, shared_ptr<Widget> faceWidget) :
	ToggleButton(move(name), move(source))
{
	SetFaceWidget(move(faceWidget));
}

ToggleButton::ToggleButton(utf8 name, shared_ptr<Sources::Source<bool>> source, unique_ptr<Widget> faceWidget) :
	ToggleButton(move(name), move(source))
{
	SetFaceWidget(move(faceWidget));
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

void ToggleButton::SetFaceWidgetImpl(unique_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

void ToggleButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled
			mStyleToggledSwitch.Set(0b10);
		}
		else
		{
			// Untoggled
			mStyleToggledSwitch.Set(0b01);
		}
	}
	else
	{
		// Noread
		mStyleToggledSwitch.Set(0b01);
	}
}

void ToggleButton::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	mInnerWidget->SetSpecifiedStyle
	(
		StyleBlock
		{
			ColorStyleSpec(newStyle.Colors),
			ModelStyleSpec(newStyle.Model),
			ButtonStyleSpec(newStyle.Buttons)
		}
	);
}
