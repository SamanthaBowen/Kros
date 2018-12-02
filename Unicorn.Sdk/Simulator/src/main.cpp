#include <iostream>
#include <optional>

#include <boost/program_options.hpp>

#include <Unicorn/Xr/XrSession.hpp>
#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenvrViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/CalibrationTool.hpp"

using namespace std;
using namespace std::filesystem;

using namespace boost::qvm;
using namespace boost::units;

namespace bp = boost::program_options;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Playgrounds;
using namespace Unicorn::Sdk::Simulator::Viewers;

namespace
{
	template <typename T>
	optional<T> try_get_as(const bp::variables_map &varMap, const string &name)
	{
		if (varMap.count(name))
			return varMap[name].as<T>();
		else
			return nullopt;
	}

	unique_ptr<CameraPlacement> MakeCameraPlacement(const optional<utf8> &devicePath, const string_view &profilePath, Length offset, int angle)
	{
		if (devicePath)
		{
			unique_ptr<CameraInfo> info = make_unique<CameraInfo>(*devicePath, path(profilePath));
			const double angleInRadians = quantity<si::plane_angle>(double(angle) * degree::degrees)/si::radians;
			const auto orientation = quat<double>(rotz_quat<double>(angleInRadians));

			return make_unique<CameraPlacement>(move(info), Pose(offset, 0*m, 0*m, orientation));
		}
		else
			return nullptr;
	}
}

int main(int argc, char **argv)
{
	bp::options_description argVarsDesc("Command Line Options");

	argVarsDesc.add_options()
		("help,?", "Print Help Message")
		("viewer,v", bp::value<string>()->default_value("desktop"), "Which viewer type to use (\"desktop\", \"openvr\", or \"tool\").")
		("ar-mono,arm", bp::value<string>(), "Path to Mono AR Camera device.")
		("ar-left,arl", bp::value<string>(), "Path to Left AR Camera device.")
		("ar-right,arr", bp::value<string>(), "Path to Right AR Camera device.")
		("ar-mono-angle", bp::value<int>()->default_value(0), "Mono AR Camera orientation (0, 90, 180, or 270).")
		("ar-left-angle", bp::value<int>()->default_value(0), "Left AR Camera orientation (0, 90, 180, or 270).")
		("ar-right-angle", bp::value<int>()->default_value(0), "Right AR Camera orientation (0, 90, 180, or 270).");

	bp::variables_map argVars;
	bp::store(bp::parse_command_line(argc, argv, argVarsDesc), argVars);
	bp::notify(argVars);

	if (argVars.count("help"))
	{
		cout << argVarsDesc;
		return EXIT_SUCCESS;
	}

	cout << "Dear Princess Celestia," << endl;

	utf8 viewerType = argVars["viewer"].as<string>();
	optional<utf8> arCameraMonoPath = try_get_as<string>(argVars, "ar-mono");
	optional<utf8> arCameraLeftPath = try_get_as<string>(argVars, "ar-left");
	optional<utf8> arCameraRightPath = try_get_as<string>(argVars, "ar-right");
	int arCameraMonoAngle = argVars["ar-mono-angle"].as<int>();
	int arCameraLeftAngle = argVars["ar-left-angle"].as<int>();
	int arCameraRightAngle = argVars["ar-right-angle"].as<int>();

	XrSession session;

	session.InvokeOnUiThread
	(
		[
			&session,
			viewerType { move(viewerType) },
			arCameraMonoPath { move(arCameraMonoPath) },
			arCameraLeftPath { move(arCameraLeftPath) },
			arCameraRightPath { move(arCameraRightPath) },
			arCameraMonoAngle, arCameraLeftAngle, arCameraRightAngle
		]
		() -> void
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			shared_ptr<Viewer> viewer;

			unique_ptr<ArCameraSet> arCameraSet =
				make_unique<ArCameraSet>
				(
					make_unique<CameraSetInfo>
					(
						MakeCameraPlacement(arCameraMonoPath, "ArCamera-Mono.xml", 0*cm, arCameraMonoAngle),
						MakeCameraPlacement(arCameraLeftPath, "ArCamera-Left.xml", -4*cm, arCameraLeftAngle),
						MakeCameraPlacement(arCameraRightPath, "ArCamera-Right.xml", 4*cm, arCameraRightAngle)
					)
				);

			if (viewerType == "desktop")
			{
				auto viewerDesktop =
					make_shared<DesktopViewer>
					(
						session.GetWindow(), session.GetInputManager(), earth,
						move(arCameraSet)
					);
				viewerDesktop->SetPosition(0*m, Human::Height::cFemale5p, 0*m);
				viewer = viewerDesktop;
			}
			else if (viewerType == "openvr")
			{
				viewer =
					make_shared<OpenvrViewer>
					(
						session.GetWindow(), earth,
						move(arCameraSet)
					);
			}
			else if (viewerType == "tool")
			{
				viewer =
					make_shared<CalibrationTool>
					(
						session.GetWindow(),
						move(arCameraSet)
					);
			}
			else
			{
				cerr << "Invalid Viewer Type" << endl;
				session.Stop();
				exit(EXIT_FAILURE);
			}

			root->AddChild(viewer);

			if (const auto viewerSimulation = dynamic_pointer_cast<SimulatorViewer>(viewer))
			{
				auto playground = make_shared<Playground>(earth, viewerSimulation.get());
				playground->SetPosition(0, Human::Height::cFemale5p, 0);
				root->AddChild(playground);
			}
		}
	);

	session.WaitForStop();
	return EXIT_SUCCESS;
}
