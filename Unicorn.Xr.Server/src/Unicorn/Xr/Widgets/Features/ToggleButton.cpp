#include "ToggleButton.hpp"

using namespace std;

using boost::optional;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;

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
	SetSize(mButtonBase->GetSize());

	mSizePreferredChangedConnection =
		mButtonBase->AddPreferredSizeChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				SetPreferredSize(n);
				SetAutoSizing(mButtonBase->GetAutoSizing());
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

ContentLinearPosition ToggleButton::GetZAlignment() const
{
	return mButtonBase->GetZAlignment();
}

void ToggleButton::SetZAlignment(ContentLinearPosition zAlignment)
{
	mButtonBase->SetZAlignment(zAlignment);
}

bool ToggleButton::GetIsAutoSizedArea() const
{
	return mButtonBase->GetIsAutoSizedArea();
}

void ToggleButton::SetIsAutoSizedArea(bool autoSizedArea)
{
	mButtonBase->SetIsAutoSizedArea(autoSizedArea);
}

bool ToggleButton::GetIsAutoSizedDepth() const
{
	return mButtonBase->GetIsAutoSizedDepth();
}

void ToggleButton::SetIsAutoSizedDepth(bool autoSizedDepth)
{
	mButtonBase->SetIsAutoSizedDepth(autoSizedDepth);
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
	if (GetValue())
		mButtonBase->SetMaxTravel(GetTheme()->GetButtonToggledMaxTravel());
	else
		mButtonBase->SetMaxTravel(GetTheme()->GetButtonMaxTravel());
}

void ToggleButton::HandleValueChanged(optional<const bool &> oldValue, optional<const bool &> newValue)
{
	if (GetValue())
	{
		// Toggled

		mButtonBase->SetIsHighlighted(true);
		mButtonBase->SetMaxTravel(GetTheme()->GetButtonToggledMaxTravel());
	}
	else
	{
		// Untoggled

		mButtonBase->SetIsHighlighted(false);
		mButtonBase->SetMaxTravel(GetTheme()->GetButtonMaxTravel());
	}
}
