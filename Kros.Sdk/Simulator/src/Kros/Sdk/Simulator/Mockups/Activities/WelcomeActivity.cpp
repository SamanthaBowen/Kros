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

#include "WelcomeActivity.hpp"

#include <Kros/XrUi/Reference/Colors.hpp>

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

WelcomeActivity::WelcomeActivity(ActivityIntent intent) :
	Activity("Welcome", DodgerBlue, move(intent)),
	//mScrollableContainer(make_unique<ScrollableContainer>()),
	//mLinearContainer(mScrollableContainer->SetWidgetUnowned(make_unique<LinearContainer>())),
	mLinearContainer(make_unique<LinearContainer>("Gravity Test", DirectionSpec::NextLine)),
	mLabel(mLinearContainer->AddWidgetUnowned(make_unique<Label>())),
	mLaunchMenuButton(mLinearContainer->AddWidgetUnowned(make_unique<ProcedureButton>([this]() { GetWindow()->RequestActivity(ActivityIntent({ "Launch Menu" })); })))
{
	//mScrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);

	{
		utf8 text =
			"Welcome to Kros SDK Simulator" "\n"
			"" "\n"
			"# Credits #" "\n"
			"" "\n"
			"The Milky Way panorama" "\n"
			"  ESO/S. Brunier" "\n"
			"" "\n"
			"# Mockup Activites #" "\n"
			"";

		mLabel->SetValue(move(text));
	}

	mLabel->SetAlignment(XrUi::Layout::Alignment::TextStartCenter);

	mLaunchMenuButton->SetFaceWidget(make_unique<Label>("l", "Launch Menu"));

	//SetWidget(mScrollableContainer.get());
	SetWidget(mLinearContainer.get());
}
