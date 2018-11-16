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

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;

namespace bp = boost::program_options;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Reference;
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

	unique_ptr<ArCamera> MakeArCamera(const optional<utf8> &devicePath, const string_view &configPath)
	{
		if (devicePath)
			return make_unique<ArCamera>(*devicePath, u8path(configPath));
		else
			return nullptr;
	}
}

int main(int argc, char **argv)
{
	bp::options_description argVarsDesc("Command Line Options");

	argVarsDesc.add_options()
		("help,?", "Print Help Message")
		("viewer,v", bp::value<string>()->default_value("desktop"), "Which viewer type to use (\"desktop\" or \"openvr\").")
		("ar-mono,arm", bp::value<string>(), "Path to Mono AR Camera device.")
		("ar-left,arl", bp::value<string>(), "Path to Left AR Camera device.")
		("ar-right,arr", bp::value<string>(), "Path to Right AR Camera device.");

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

	XrSession session;

	session.InvokeOnUiThread
	(
		[
			&session,
			viewerType { move(viewerType) },
			arCameraMonoPath { move(arCameraMonoPath) },
			arCameraLeftPath { move(arCameraLeftPath) },
			arCameraRightPath { move(arCameraRightPath) }
		]
		() -> void
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			shared_ptr<Unicorn::Sdk::Simulator::Viewers::Viewer> viewer;

			if (viewerType == "desktop")
			{
				auto viewerDesktop =
					make_shared<DesktopViewer>
					(
						session.GetWindow(), session.GetInputManager(), earth,
						MakeArCamera(arCameraMonoPath, "ArCamera-Mono.xml")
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
						MakeArCamera(arCameraMonoPath, "ArCamera-Mono.xml"),
						MakeArCamera(arCameraLeftPath, "ArCamera-Left.xml"),
						MakeArCamera(arCameraRightPath, "ArCamera-Right.xml")
					);
			}
			else
			{
				cerr << "Invalid Viewer Type" << endl;
				session.Stop();
				exit(EXIT_FAILURE);
			}

			root->AddChild(viewer);

			auto playground = make_shared<Playground>(earth, viewer.get());
			playground->SetPosition(0, Human::Height::cFemale5p, 0);
			root->AddChild(playground);
		}
	);

	session.WaitForStop();
	return EXIT_SUCCESS;
}
