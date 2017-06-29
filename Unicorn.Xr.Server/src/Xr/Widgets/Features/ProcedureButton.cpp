#include "ProcedureButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Flow;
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

	mPressedConnection =
		mButtonBase->AddPressedHandler
		(
			[this]()
			{
				GetValue()();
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

ContentAlignment::LinearPosition ProcedureButton::GetZAlignment() const
{
	return mButtonBase->GetZAlignment();
}

void ProcedureButton::SetZAlignment(ContentAlignment::LinearPosition zAlignment)
{
	mButtonBase->SetZAlignment(zAlignment);
}

void ProcedureButton::HandleSizeChanged(const vec<double, 3> &oldSize, const vec<double, 3> &newSize)
{
	mButtonBase->SetSize(newSize);
}
