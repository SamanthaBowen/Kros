#include "WelcomeActivity.hpp"

#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Containers;
using namespace Unicorn::Xr::Widgets::Features;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Activities;
using namespace Unicorn::Sdk::Simulator::Reference;

WelcomeActivity::WelcomeActivity(ActivityIntent intent) :
	Activity("Welcome", DogerBlue, move(intent), make_unique<ScrollableContainer>()),
	mContainer(static_cast<ScrollableContainer *>(GetWidget())),
	mLabel(mContainer->SetWidgetUnowned(make_unique<Label>()))
{
	mContainer->SetSecondaryScrollBarVisibility(ScrollableContainer::ScrollBarVisibility::Always);

	{
		utf8 text =
			"# Welcome to Unicorn SDK Simulator #" "\n"
			"" "\n"
			"## Credits ##" "\n"
			"" "\n"
			"The Milky Way panorama" "\n"
			"  ESO/S. Brunier";

		mLabel->SetValue(move(text));
	}

	mLabel->SetAlignment(Xr::Layout::Alignment::TextStartCenter);
}
