#include "ProcedureButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

ProcedureButton::ProcedureButton() :
	ProcedureButton("Procedure Button")
{
}

ProcedureButton::ProcedureButton(const utf8 &name) :
	ProcedureButton(name, [](){})
{
}

ProcedureButton::ProcedureButton(const utf8 &name, const shared_ptr<Source<function<void ()>>> &source) :
	WrapperFeature(name, source)
{
	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mInnerWidget->SetIsHighlighted(true);
				GetValue()();
			}
		);

	mReleasedConnection =
		mInnerWidget->AddReleasedHandler
		(
			[this]()
			{
				mInnerWidget->SetIsHighlighted(false);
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

Widget *ProcedureButton::GetFaceWidget() const
{
	return mInnerWidget->GetFaceWidget();
}

void ProcedureButton::SetFaceWidget(Widget *faceWidget)
{
	mInnerWidget->SetFaceWidget(faceWidget);
}

void ProcedureButton::SetFaceWidget(shared_ptr<Widget> faceWidget)
{
	mInnerWidget->SetFaceWidget(move(faceWidget));
}

void ProcedureButton::HandleThemeChanged()
{
	mInnerWidget->SetCurrentMaxTravel(GetTheme()->GetButtonMaxTravel());
	mInnerWidget->SetMaxMaxTravel(GetTheme()->GetButtonMaxTravel());
}
