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
	WrapperFeature(name, source)
{
	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				SetValue(!GetValue());
			}
		);

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
			mInnerWidget->SetIsHighlighted(true);
		else
			mInnerWidget->SetIsHighlighted(false);
	}
	else
		mInnerWidget->SetIsHighlighted(false);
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

void ToggleButton::HandleThemeChanged()
{
	auto theme = GetTheme();

	mInnerWidget->SetMaxMaxTravel(theme->GetButtonMaxTravel());

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
			mInnerWidget->SetCurrentMaxTravel(theme->GetButtonToggledMaxTravel());
		else
			mInnerWidget->SetCurrentMaxTravel(theme->GetButtonMaxTravel());
	}
	else
		mInnerWidget->SetCurrentMaxTravel((theme->GetButtonMaxTravel() + theme->GetButtonToggledMaxTravel())/2);
}

void ToggleButton::HandleValueChanged(const optional<bool> &oldValue, const optional<bool> &newValue)
{
	auto theme = GetTheme();

	if (auto valueOpt = TryGetValue())
	{
		if (*valueOpt)
		{
			// Toggled

			mInnerWidget->SetIsHighlighted(true);
			mInnerWidget->SetCurrentMaxTravel(theme->GetButtonToggledMaxTravel());
		}
		else
		{
			// Untoggled

			mInnerWidget->SetIsHighlighted(false);
			mInnerWidget->SetCurrentMaxTravel(theme->GetButtonMaxTravel());
		}
	}
	else
	{
		// Noread

		mInnerWidget->SetIsHighlighted(false);
		mInnerWidget->SetCurrentMaxTravel((theme->GetButtonMaxTravel() + theme->GetButtonToggledMaxTravel())/2);
	}
}
