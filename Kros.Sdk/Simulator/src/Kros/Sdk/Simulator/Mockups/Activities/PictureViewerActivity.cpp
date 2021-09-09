#include "PictureViewerActivity.hpp"

#include <Kros/XrUi/Widgets/Features/PictureView.hpp>

#include "Kros/Sdk/Simulator/Actions/Edit.hpp"
#include "Kros/Sdk/Simulator/Actions/Misc.hpp"
#include "Kros/Sdk/Simulator/Reference/Colors.hpp"

using namespace std;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Activities;
using namespace Kros::Sdk::Simulator::Reference;

PictureViewerActivity::PictureViewerActivity(ActivityIntent intent) :
	Activity("Demo Picture", DarkCyan, move(intent), make_unique<PictureView>(filesystem::path("data/images/Test Logo.png")))
{
	AddActionSet(Actions::File::ActionSet);
	AddActionSet(Actions::View::ActionSet);
	AddActionSet(Actions::Edit::ActionSet);
	AddActionSet(Actions::Connect::ActionSet);
}
