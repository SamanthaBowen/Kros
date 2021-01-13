#include "WelcomeActivity.hpp"

#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Containers;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Reference;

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
