/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "ProcedureButton.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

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
