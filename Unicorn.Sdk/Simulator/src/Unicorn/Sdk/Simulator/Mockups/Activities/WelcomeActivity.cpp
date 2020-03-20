#include "WelcomeActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

WelcomeActivity::WelcomeActivity(ActivityIntent intent) :
	Activity("Welcome", DogerBlue, move(intent)),
	//mScrollableContainer(make_unique<ScrollableContainer>()),
	//mLinearContainer(mScrollableContainer->SetWidgetUnowned(make_unique<LinearContainer>())),
	mLinearContainer(make_unique<LinearContainer>(DirectionSpec::NextLine)),
	mLabel(mLinearContainer->AddWidgetUnowned(make_unique<Label>())),
	mNewEmailButton(mLinearContainer->AddWidgetUnowned(make_unique<ProcedureButton>([this]() { GetWindow()->RequestActivity(ActivityIntent({ "New", "Email Draft" })); })))
{
	//mScrollableContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);

	{
		utf8 text =
			"Welcome to Unicorn SDK Simulator" "\n"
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

	mLabel->SetAlignment(Xr::Layout::Alignment::TextStartCenter);

	mNewEmailButton->SetFaceWidget(make_unique<Label>("l", "New Email Draft"));

	//SetWidget(mScrollableContainer.get());
	SetWidget(mLinearContainer.get());
	mLabel->SetDebugSizeBoxIsVisible(true);
	mNewEmailButton->SetDebugSizeBoxIsVisible(true);
}
