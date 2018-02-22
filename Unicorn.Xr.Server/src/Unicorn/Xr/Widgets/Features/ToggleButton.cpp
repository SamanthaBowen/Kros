#include "ToggleButton.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Sources;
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

ToggleButton::ToggleButton(const utf8 &name) :
	ToggleButton(name, false)
{
}

ToggleButton::ToggleButton(const utf8 &name, const shared_ptr<Source<bool>> &source) :
	Feature(name, source),
	mButtonBase(AddChild(yield_shared(new ButtonBase())))
{
	SetPreferredSize(mButtonBase->GetPreferredSize());

	mSizeMinimumChangedConnection =
		mButtonBase->AddMinimumSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetMinimumSize(n);
			}
		);

	mSizeMaximumChangedConnection =
		mButtonBase->AddMaximumSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetMaximumSize(n);
			}
		);

	mSizePreferredChangedConnection =
		mButtonBase->AddPreferredSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetPreferredSize(n);
			}
		);

	mPressedConnection =
		mButtonBase->AddPressedHandler
		(
			[this]()
			{
				SetValue(!GetValue());
			}
		);

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
			mButtonBase->SetIsHighlighted(true);
		else
			mButtonBase->SetIsHighlighted(false);
	}
	else
		mButtonBase->SetIsHighlighted(false);
}

ToggleButton::ToggleButton(const utf8 &name, bool value) :
	ToggleButton
	(
		name,
		static_pointer_cast<Source<bool>>
		(
			make_shared<StorageSource<bool>>(value)
		)
	)
{
}

const shared_ptr<Widget> &ToggleButton::GetFaceWidget() const
{
	return mButtonBase->GetFaceWidget();
}

void ToggleButton::SetFaceWidget(const shared_ptr<Widget> &faceWidget)
{
	mButtonBase->SetFaceWidget(faceWidget);
}

void ToggleButton::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mButtonBase->SetSize(newSize);
}

void ToggleButton::HandleThemeChanged()
{
	auto theme = GetTheme();

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
			mButtonBase->SetMaxTravel(theme->GetButtonToggledMaxTravel());
		else
			mButtonBase->SetMaxTravel(theme->GetButtonMaxTravel());
	}
	else
		mButtonBase->SetMaxTravel((theme->GetButtonMaxTravel() + theme->GetButtonToggledMaxTravel())/2);
}

void ToggleButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	auto theme = GetTheme();

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled

			mButtonBase->SetIsHighlighted(true);
			mButtonBase->SetMaxTravel(theme->GetButtonToggledMaxTravel());
		}
		else
		{
			// Untoggled

			mButtonBase->SetIsHighlighted(false);
			mButtonBase->SetMaxTravel(theme->GetButtonMaxTravel());
		}
	}
	else
	{
		// Noread

		mButtonBase->SetIsHighlighted(false);
		mButtonBase->SetMaxTravel((theme->GetButtonMaxTravel() + theme->GetButtonToggledMaxTravel())/2);
	}
}
