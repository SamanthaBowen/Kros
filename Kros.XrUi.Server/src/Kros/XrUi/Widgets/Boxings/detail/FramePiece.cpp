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

#include "FramePiece.hpp"

using namespace std;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail;

FramePiece::FramePiece(utf8 name) :
	UiElement(move(name))
{
}

bool FramePiece::GetTouchTargetableImpl() const
{
	return GetMode() != Mode::Invisible;
}

bool FramePiece::GetGrabTargetableImpl() const
{
	return GetMode() == Mode::Solid;
}

void FramePiece::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	return mIsTouchedChanged(oldIsTouched, newIsTouched);
}

void FramePiece::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	mGrabChanged(grab, true);
}

void FramePiece::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabChanged(grab, false);
}
