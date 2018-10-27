#include <iostream>

#include <Unicorn/Xr/XrSession.hpp>
#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenvrViewer.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Sdk::Simulator::Playgrounds;
using namespace Unicorn::Sdk::Simulator::Viewers;

int main(int argc, char **argv)
{
	cout << "Dear Princess Celestia," << endl;

	utf8 arCameraPath = "/dev/video0";

	if (argc >= 1)
		arCameraPath = argv[1];

	XrSession session;

	session.InvokeOnUiThread
	(
		[&session, arCameraPath { move (arCameraPath) }]()
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			//auto viewer = yield_shared(new DesktopViewer(session.GetWindow(), session.GetInputManager(), earth));
			//viewer->SetPosition(0*m, Human::Height::cFemale5p, 0*m);
			auto viewer = yield_shared(new OpenvrViewer(session.GetWindow(), earth, arCameraPath));
			root->AddChild(viewer);

			auto playground = yield_shared(new Playground(earth, viewer));
			playground->SetPosition(0, Human::Height::cFemale5p, 0);
			root->AddChild(playground);
		}
	);

	session.WaitForStop();
	return 0;
}
