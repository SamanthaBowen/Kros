#include "ProcedureButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Xr::Widgets::Features::Sources;

ProcedureButton::ProcedureButton() :
	ProcedureButton("Procedure Button")
{
}

ProcedureButton::ProcedureButton(const utf8 &name) :
	ProcedureButton(name, [](){})
{
}

ProcedureButton::ProcedureButton(const utf8 &name, const shared_ptr<Source<function<void ()>>> &source) :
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
				mButtonBase->SetIsHighlighted(true);
				GetValue()();
			}
		);

	mReleasedConnection =
		mButtonBase->AddReleasedHandler
		(
			[this]()
			{
				mButtonBase->SetIsHighlighted(false);
			}
		);
}

ProcedureButton::ProcedureButton(const utf8 &name, const function<void ()> &value) :
	ProcedureButton
	(
		name,
		static_pointer_cast<Source<function<void ()>>>
		(
			make_shared<StorageSource<function<void ()>>>(value)
		)
	)
{
}

ContentLinearPosition ProcedureButton::GetZAlignment() const
{
	return mButtonBase->GetZAlignment();
}

void ProcedureButton::SetZAlignment(ContentLinearPosition zAlignment)
{
	mButtonBase->SetZAlignment(zAlignment);
}

bool ProcedureButton::GetIsAutoSizedArea() const
{
	return mButtonBase->GetIsAutoSizedArea();
}

void ProcedureButton::SetIsAutoSizedArea(bool autoSizedArea)
{
	mButtonBase->SetIsAutoSizedArea(autoSizedArea);
}

bool ProcedureButton::GetIsAutoSizedDepth() const
{
	return mButtonBase->GetIsAutoSizedDepth();
}

void ProcedureButton::SetIsAutoSizedDepth(bool autoSizedDepth)
{
	mButtonBase->SetIsAutoSizedDepth(autoSizedDepth);
}

const shared_ptr<Widget> &ProcedureButton::GetFaceWidget() const
{
	return mButtonBase->GetFaceWidget();
}

void ProcedureButton::SetFaceWidget(const shared_ptr<Widget> &faceWidget)
{
	mButtonBase->SetFaceWidget(faceWidget);
}

void ProcedureButton::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mButtonBase->SetSize(newSize);
}

void ProcedureButton::HandleThemeChanged()
{
	mButtonBase->SetMaxTravel(GetTheme()->GetButtonMaxTravel());
}
