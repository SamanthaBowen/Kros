#include "ProcedureButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

ProcedureButton::ProcedureButton() :
	ProcedureButton("Procedure Button")
{
}

ProcedureButton::ProcedureButton(function<void ()> value) :
	ProcedureButton("Procedure Button", move(value))
{
}

ProcedureButton::ProcedureButton(shared_ptr<Source<function<void ()>>> source) :
	ProcedureButton("Procedure Button", move(source))
{
}

ProcedureButton::ProcedureButton(const utf8 &name) :
	ProcedureButton(name, [](){})
{
}

ProcedureButton::ProcedureButton(utf8 name, shared_ptr<Source<function<void ()>>> source) :
	WrapperFeature(move(name), move(source)),
	mStylePressedSwitch(CreateStylePseudoTagSwitch(StylePseudoTag::Pressed))
{
	mPressedConnection =
		mInnerWidget->AddPressedHandler
		(
			[this]()
			{
				mStylePressedSwitch.Set(true);
				GetValue()();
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
}

ProcedureButton::ProcedureButton(utf8 name, function<void ()> value) :
	ProcedureButton
	(
		move(name),
		static_pointer_cast<Source<function<void ()>>>
		(
			make_shared<StorageSource<function<void ()>>>(move(value))
		)
	)
{
}

ProcedureButton::ProcedureButton(utf8 name, shared_ptr<Source<function<void ()>>> source, shared_ptr<Widget> faceWidget) :
	ProcedureButton(move(name), move(source))
{
	SetFaceWidget(move(faceWidget));
}

ProcedureButton::ProcedureButton(utf8 name, shared_ptr<Source<function<void ()>>> source, unique_ptr<Widget> faceWidget) :
	ProcedureButton(move(name), move(source))
{
	SetFaceWidget(move(faceWidget));
}

ProcedureButton::ProcedureButton(utf8 name, function<void ()> value, unique_ptr<Widget> faceWidget) :
	ProcedureButton(move(name), move(value))
{
	SetFaceWidget(move(faceWidget));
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

void ProcedureButton::HandleEffectiveStyleChanged(const Styling::Style &oldStyle, const Styling::Style &newStyle)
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
