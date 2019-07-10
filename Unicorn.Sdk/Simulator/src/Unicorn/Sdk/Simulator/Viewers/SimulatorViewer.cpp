#include "SimulatorViewer.hpp"

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>

using namespace std;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;

using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Viewers;

SimulatorViewer::SimulatorViewer(Earth *earth) :
	SimulatorViewer("Simulator Viewer", earth)
{
}

SimulatorViewer::SimulatorViewer(const Utils::Text::utf8 &name, Earth *earth) :
	Viewer(name)
{
	// Nintendo NY (10 Rockefeller Plaza, New York, NY 10020)
	const auto geoNyNintendo = Wgs(40.758077*degree::degrees, -73.979443*degree::degrees);

	const auto fixedOrigin = make_shared<FixedMeasurer>(Status(geoNyNintendo));
	mGeolocationMeasurer = make_shared<TrackedEntityMeasurer>(fixedOrigin, this);

	AddChild(make_shared<EarthView>(earth, mGeolocationMeasurer));
}

shared_ptr<Measurer> SimulatorViewer::GetGeolocationMeasurer()
{
	return mGeolocationMeasurer;
}

unique_ptr<RemoteSkeletonController> SimulatorViewer::CreateSkeletonController()
{
	//return make_unique<LeapMotionV2>();

	string remoteServerAddress;
	string remotePassphrase;

	cout << "Remote Skeleton Server Address (or \"none\" to disable Remote Skeleton): " << flush;
	cin >> remoteServerAddress;

	if (remoteServerAddress != "none")
	{
		cout << "Remote Skeleton Passphrase: " << flush;
		cin >> remotePassphrase;

		return make_unique<RemoteSkeletonController>(remoteServerAddress, remotePassphrase);
	}
	else
		return nullptr;
}
