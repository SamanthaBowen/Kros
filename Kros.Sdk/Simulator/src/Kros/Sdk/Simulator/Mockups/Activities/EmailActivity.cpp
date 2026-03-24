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

#include "EmailActivity.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"
#include "Kros/Sdk/Simulator/Mockups/EmailPanel.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;

EmailActivity::EmailActivity(ActivityIntent intent) :
	Activity("New Email Draft", Tomato, move(intent), make_unique<EmailPanel>())
{
	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::View::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
	AddActionSet(Actions::Connect::ActionSet);
}
