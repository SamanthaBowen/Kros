#include <iostream>
#include <optional>

#include <boost/program_options.hpp>

#include <Unicorn/Xr/XrUiSession.hpp>
#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include "Unicorn/Sdk/Simulator/VirtualRoom.hpp"
#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "Unicorn/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenvrViewer.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/OpenxrViewer.hpp"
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

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Controllers;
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

	unique_ptr<CameraInfo> MakeCameraInfo(const optional<utf8> &devicePath, int angle, const optional<string_view> &profilePath)
	{
		if (devicePath)
		{
			CameraOrientation orientation;

			switch (angle)
			{
				case 0:
					orientation = CameraOrientation::Identity;
					break;
				case 90:
					orientation = CameraOrientation::_90DegreesCc;
					break;
				case 180:
					orientation = CameraOrientation::_180DegreesCc;
					break;
				case 270:
					orientation = CameraOrientation::_270DegreesCc;
					break;
				default:
					throw invalid_argument("Angle must be 0, 90, 180, or 270.");
					break;
			}

			return make_unique<CameraInfo>(*devicePath, orientation, profilePath ? path(*profilePath) : CameraProfile());
		}
		else
			return nullptr;
	}

	unique_ptr<CameraSetInfo> MakeCameraSetInfo
	(
		unique_ptr<CameraInfo> &&monoInfo,
		unique_ptr<CameraInfo> &&leftInfo,
		unique_ptr<CameraInfo> &&rightInfo,
		bool useSetCalibrationFile
	)
	{
		if (useSetCalibrationFile)
		{
			return
				make_unique<CameraSetInfo>
				(
					path("ArCameraSet.xml"),
					move(monoInfo),
					move(leftInfo),
					move(rightInfo)
				);
		}
		else
		{
			return
				make_unique<CameraSetInfo>
				(
					monoInfo ? make_unique<CameraPlacement>(move(monoInfo), Pose( 0*cm, 0*m, 0*m)) : nullptr,
					leftInfo ? make_unique<CameraPlacement>(move(leftInfo), Pose(-4*cm, 0*m, 0*m)) : nullptr,
					rightInfo ? make_unique<CameraPlacement>(move(rightInfo), Pose( 4*cm, 0*m, 0*m)) : nullptr
				);
		}
	}
}

int main(int argc, char **argv)
{
	bp::options_description argVarsDesc("Command Line Options");

	argVarsDesc.add_options()
		("help,?", "Print Help Message")
		("viewer,v", bp::value<string>()->default_value("desktop"), "Which viewer type to use (\"desktop\", \"openxr\", \"openvr\", or \"tool\").")
		("room,r", "Have a virtual room.")
		("ar-mono,arm", bp::value<string>(), "Path to Mono AR Camera device.")
		("ar-left,arl", bp::value<string>(), "Path to Left AR Camera device.")
		("ar-right,arr", bp::value<string>(), "Path to Right AR Camera device.")
		// TODO: ("ar-stereo,ars", bp::value<string>(), "Path to Stereo (side-by-side) AR Camera device.")
		("ar-mono-angle", bp::value<int>()->default_value(0), "Mono AR Camera orientation (0, 90, 180, or 270).")
		("ar-left-angle", bp::value<int>()->default_value(0), "Left AR Camera orientation (0, 90, 180, or 270).")
		("ar-right-angle", bp::value<int>()->default_value(0), "Right AR Camera orientation (0, 90, 180, or 270).")
		("skeleton,s", bp::value<string>()->default_value("none"), "Which skeleton controller type to use (\"none\", \"leap-v2\", or \"remote\").")
		("rs-host,rsh", bp::value<string>(), "If using Remote Skeleton Controller, the server's IP address.")
		("rs-passphrase,rsp", bp::value<string>(), "If using Remote Skeleton Controller, the passphrase.");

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
	bool hasVirtualRoom = argVars.count("room");
	optional<utf8> arCameraMonoPath = try_get_as<string>(argVars, "ar-mono");
	optional<utf8> arCameraLeftPath = try_get_as<string>(argVars, "ar-left");
	optional<utf8> arCameraRightPath = try_get_as<string>(argVars, "ar-right");
	// TODO: optional<utf8> arCameraStereoPath = try_get_as<string>(argVars, "ar-stereo");
	int arCameraMonoAngle = argVars["ar-mono-angle"].as<int>();
	int arCameraLeftAngle = argVars["ar-left-angle"].as<int>();
	int arCameraRightAngle = argVars["ar-right-angle"].as<int>();
	utf8 skeletonType = argVars["skeleton"].as<string>();
	optional<utf8> remoteSkeletonHost = try_get_as<string>(argVars, "rs-host");
	optional<utf8> remoteSkeletonPassphrase = try_get_as<string>(argVars, "rs-passphrase");

	XrUiSession session;

	session.InvokeOnUiThread
	(
		[
			&session,
			viewerType { move(viewerType) },
			hasVirtualRoom,
			arCameraMonoPath { move(arCameraMonoPath) },
			arCameraLeftPath { move(arCameraLeftPath) },
			arCameraRightPath { move(arCameraRightPath) },
			arCameraMonoAngle, arCameraLeftAngle, arCameraRightAngle,
			skeletonType,
			remoteSkeletonHost,
			remoteSkeletonPassphrase
		]
		() -> void
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();
			const auto isTool = (viewerType == "tool");

			shared_ptr<Viewer> viewer;

			unique_ptr<ArCameraSet> arCameraSet = nullptr;
			unique_ptr<CameraInfo> arMonoInfo;
			unique_ptr<CameraInfo> arLeftInfo;
			unique_ptr<CameraInfo> arRightInfo;

			if (isTool and !(arCameraLeftPath and arCameraRightPath))
			{
				arMonoInfo = MakeCameraInfo(arCameraMonoPath, arCameraMonoAngle, nullopt);
				arLeftInfo = MakeCameraInfo(arCameraLeftPath, arCameraLeftAngle, nullopt);
				arRightInfo = MakeCameraInfo(arCameraRightPath, arCameraRightAngle, nullopt);
			}
			else
			{
				arMonoInfo = MakeCameraInfo(arCameraMonoPath, arCameraMonoAngle, "ArCamera-Mono.xml");
				arLeftInfo = MakeCameraInfo(arCameraLeftPath, arCameraLeftAngle, "ArCamera-Left.xml");
				arRightInfo = MakeCameraInfo(arCameraRightPath, arCameraRightAngle, "ArCamera-Right.xml");
			}

			// Only bother reading a config file and creating a camera set if there are any cameras.
			if (arMonoInfo or arLeftInfo or arRightInfo)
			{
				arCameraSet =
					make_unique<ArCameraSet>
					(
						MakeCameraSetInfo
						(
							move(arMonoInfo),
							move(arLeftInfo),
							move(arRightInfo),
							!isTool
						)
					);
			}

			optional<RemoteSkeletonAuthority> remoteSkeletonAuthority;

			if (skeletonType == "none")
				;
			else if (skeletonType == "leap-v2")
				throw logic_error("Not yet supported.");
			else if (skeletonType == "remote")
			{
				string remoteSkeletonHostV;
				string remoteSkeletonPassphraseV;

				if (remoteSkeletonHost)
					remoteSkeletonHostV = *remoteSkeletonHost;
				else
				{
					cout << "Remote Skeleton Host IP Address: " << flush;
					cin >> remoteSkeletonHostV;
				}

				if (remoteSkeletonPassphrase)
					remoteSkeletonPassphraseV = *remoteSkeletonPassphrase;
				else
				{
					cout << "Remote Skeleton Passphrase: " << flush;
					cin >> remoteSkeletonPassphraseV;
				}

				remoteSkeletonAuthority.emplace
				(
					utf8_view(remoteSkeletonHostV),
					utf8_view(remoteSkeletonPassphraseV)
				);
			}

			if (viewerType == "desktop")
			{
				auto viewerDesktop =
					make_shared<DesktopViewer>
					(
						session.GetWindow(), session.GetInputManager(), earth,
						move(arCameraSet),
						remoteSkeletonAuthority
					);
				viewerDesktop->SetPosition(0*m, Human::Height::cFemale5p, 0*m);
				viewer = viewerDesktop;
			}
			else if (viewerType == "openxr")
			{
				viewer =
					make_shared<OpenxrViewer>
					(
						session.GetWindow(), earth,
						// TODO: move(arCameraSet),
						remoteSkeletonAuthority
					);
			}
			else if (viewerType == "openvr")
			{
				viewer =
					make_shared<OpenvrViewer>
					(
						session.GetWindow(), earth,
						move(arCameraSet),
						remoteSkeletonAuthority
					);
			}
			else if (viewerType == "tool")
			{
				viewer =
					make_shared<CalibrationTool>
					(
						session.GetWindow(), session.GetInputManager(),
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
				if (hasVirtualRoom)
					root->AddChild(make_unique<VirtualRoom>(root->GetTheme()));
				
				auto playground = make_shared<Playground>(earth, viewerSimulation.get());
				playground->SetPosition(0, Human::Height::cFemale5p, 0);
				root->AddChild(playground);
			}
		}
	);

	session.WaitForStop();
	return EXIT_SUCCESS;
}
