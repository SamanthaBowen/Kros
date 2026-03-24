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

#include "PictureViewerActivity.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Widgets/Features/PictureView.hpp>

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"

using namespace std;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

PictureViewerActivity::PictureViewerActivity(ActivityIntent intent) :
	Activity("Demo Picture", DarkCyan, move(intent), make_unique<PictureView>(filesystem::path("data/images/Test Logo.png")))
{
	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::View::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
	AddActionSet(Actions::Connect::ActionSet);
}
