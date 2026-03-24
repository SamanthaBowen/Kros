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

#include "Hand.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Kros::XrUi::Input::Skeletons;

Hand::Hand(Handedness side, Joint *wrist) :
	Carpus(wrist)
{
	// TODO: Carpus Tail Site (Cmc Average?)

	Skeleton::ConnectTree
	(
		Carpus,
		Palm.Center,
		Back.Center,
		Thumb.Cmc,
		FirstFinger.Cmc,
		SecondFinger.Cmc,
		ThirdFinger.Cmc,
		ForthFinger.Cmc
	);
}
