#include <iostream>

#include <Unicorn/Xr/XrSession.hpp>
#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/SimulatorViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenvrSimulatorViewer.hpp"

using namespace std;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Sdk::Simulator::Playgrounds;
using namespace Unicorn::Sdk::Simulator::Viewers;

int main()
{
	cout << "Dear Princess Celestia," << endl;

	XrSession session;

	cout << "Adding Simulator Entities" << endl;

	session.InvokeOnUiThread
	(
		[&session]()
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			auto viewer = yield_shared(new SimulatorViewer(session.GetWindow(), session.GetInputManager(), earth));
			viewer->SetPosition(0*m, Human::Height::cFemale5p, 0*m);
			//viewer = yield_shared(new Xr::Viewers::OpenvrSimulatorViewer(session.GetmWindow(), mEarth));
			root->AddChild(viewer);

			auto playground = yield_shared(new Playground(earth, viewer));
			playground->SetPosition(0, Human::Height::cFemale5p, 0);
			root->AddChild(playground);
		}
	);

	cout << "Done" << endl;

	session.WaitForStop();
	return 0;
}
