/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include <iostream>
#include <optional>
#include <string>

#include <absl/flags/flag.h>
#include <absl/flags/declare.h>
#include <boost/program_options.hpp>

#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>
#include <Kros/Aux/Media/Nodes/Tee.hpp>
#include <Kros/Aux/Media/Sinks/NullSink.hpp>
#include <Kros/Aux/Media/Sources/NullSource.hpp>
#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>
#include <Kros/Aux/Media/Video/Codecs/StereoCodec.hpp>
#include <Kros/Aux/Media/Video/Filters/StereoLabeler.hpp>
#include <Kros/Aux/Media/Video/Nodes/StereoSplitter.hpp>

#include <Kros/XrUi/XrUiSession.hpp>
#include <Kros/XrUi/Layers/RlLayer.hpp>
#include <Kros/XrUi/Layers/UiLayer.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "Kros/Sdk/Simulator/RlCameraSet.hpp"
#include "Kros/Sdk/Simulator/VirtualRoom.hpp"
#include "Kros/Sdk/Simulator/Controllers/MediapipeHandsController.hpp"
#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "Kros/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Kros/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/OpenvrViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/OpenxrViewer.hpp"

using namespace std;
using namespace std::filesystem;

using namespace boost::qvm;
using namespace boost::units;

namespace bp = boost::program_options;

using namespace Kros::Utils::Text;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Nodes;
using namespace Kros::Aux::Media::Sinks;
using namespace Kros::Aux::Media::Sources;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Codecs;
using namespace Kros::Aux::Media::Video::Filters;
using namespace Kros::Aux::Media::Video::Nodes;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Reference;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Playgrounds;
using namespace Kros::Sdk::Simulator::Viewers;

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
}

#ifdef KROS_WITH_MEDIAPIPE
	// Messing with this flag is required to override MediaPipe's default graph file locations.
	ABSL_DECLARE_FLAG(std::string, resource_root_dir);
#endif

int main(int argc, char** argv)
{
	#ifdef KROS_WITH_MEDIAPIPE
		absl::SetFlag(&FLAGS_resource_root_dir, "data");
	#endif

	bp::options_description argVarsDesc("Command Line Options");

	argVarsDesc.add_options()
		("help,?", "Print Help Message")
		("viewer,v", bp::value<string>()->default_value("desktop"), "Which viewer type to use (\"desktop\", \"openxr\", or \"openvr\").")
		("room,r", "Have a virtual room.")
		("rl-optics", bp::value<string>()->default_value("fallback"), "Which type of optics configuration to use (\"opencv\", \"stereolabs\", \"fallback\").")
		("rl-fps", bp::value<int32_t>(), "RL (real life) camera frames-per-second.")
		("rl-stereo", bp::value<string>(), "Device path to Stereo (side-by-side) RL (real life) camera.")
		("rl-mono", bp::value<string>(), "Device path to Mono RL (real life) camera.")
		("rl-mono-null", bp::value<bool>()->default_value(false), "Use Mono RL (real life) camera with null video source if no camera device paths are given.")
		("skeleton,s", bp::value<string>()->default_value("none"), "Which skeleton controller type to use (\"none\", \"leap-v2\", or \"remote\").")
		("rs-host,rsh", bp::value<string>(), "If using Remote Skeleton Controller, the server's IP address.")
		("rs-passphrase,rsp", bp::value<string>(), "If using Remote Skeleton Controller with a passphrase, the passphrase.")
		("rs-tls,rst", bp::value<bool>()->default_value(false), "If using Remote Skeleton Controller, whether to use TLS.");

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

	RlCameraSet::OpticsConfigType rlCameraOpticsType;

	{
		const auto rlCameraOpticsTypeStr = argVars["rl-optics"].as<string>();

		if (rlCameraOpticsTypeStr == "opencv")
			rlCameraOpticsType = RlCameraSet::OpticsConfigType::Opencv;
		else if (rlCameraOpticsTypeStr == "stereolabs")
			rlCameraOpticsType = RlCameraSet::OpticsConfigType::Stereolabs;
		else if (rlCameraOpticsTypeStr == "fallback")
			rlCameraOpticsType = RlCameraSet::OpticsConfigType::Fallback;
		else
		{
			cerr << "Invalid Optics Type" << endl;
			return EXIT_FAILURE;
		}
	}

	optional<int32_t> rlFps = try_get_as<int32_t>(argVars, "rl-fps");
	optional<RlCameraSet::Frequency> rlFramerate =
		rlFps ? optional<RlCameraSet::Frequency>(*rlFps * si::hertz) : optional<RlCameraSet::Frequency>(nullopt);

	optional<string> rlCameraStereo = try_get_as<string>(argVars, "rl-stereo");
	optional<string> rlCameraCenter = try_get_as<string>(argVars, "rl-mono");

	utf8 skeletonType = argVars["skeleton"].as<string>();
	optional<utf8> remoteSkeletonHost = try_get_as<string>(argVars, "rs-host");
	optional<utf8> remoteSkeletonPassphrase = try_get_as<string>(argVars, "rs-passphrase");
	const auto remoteSkeletonUseTls = argVars["rs-tls"].as<bool>();

	optional<RlCameraSet> rlCameraSet;

	if (rlCameraStereo)
	{
		if (rlCameraCenter)
		{
			cerr << "Can't have both a stereo camera device path and a mono camera device path." << endl;
			return EXIT_FAILURE;
		}
		else
			rlCameraSet = RlCameraSet::FromStereo(*rlCameraStereo, rlCameraOpticsType, rlFramerate);
		
	}
	else if (rlCameraCenter)
		rlCameraSet = RlCameraSet::FromMono(*rlCameraCenter, rlCameraOpticsType, rlFramerate);
	else if (argVars["rl-mono-null"].as<bool>())
		rlCameraSet = RlCameraSet::FromSeparate(make_shared<NullSource>()->GetPin(), nullptr, nullptr, rlCameraOpticsType);

	XrUiSession session;

	session.BeginInvokeOnUiThread
	(
		[
			&session,
			viewerType { move(viewerType) },
			hasVirtualRoom,
			rlCameraSet { move(rlCameraSet) },
			skeletonType,
			remoteSkeletonHost,
			remoteSkeletonPassphrase,
			remoteSkeletonUseTls
		]
		() mutable -> void
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			shared_ptr<Viewer> viewer;

			function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory;

			if (skeletonType == "none")
				;
			else if (skeletonType == "mediapipe")
			{
				#ifdef KROS_WITH_MEDIAPIPE
					if (rlCameraSet)
					{
						skeletonControllerFactory =
							[](SimulatorViewer *viewer)
							{
								return make_unique<MediapipeHandsController>(viewer->GetRlLayer());
							};

						// Since MediapipeHandsController requires absolute focal lengths, we need to set fallback values if needed.

						auto &frameOptics = rlCameraSet->GetOptics();

						for (const auto channel : frameOptics.GetChannels())
						{
							auto &view = frameOptics.GetView(channel);
							
							if (!view.GetIntrinsic().GetFocalLength())
							{
								const auto viewCenter = view.GetCenter();
								auto viewOptics = view.GetIntrinsic().GetWithFocalLength(4*cm);
								view = Video::Optics::OpticalView(viewCenter, move(viewOptics));
							}
						}
					}
				#else
					throw invalid_argument("Kros not built with MediaPipe support.");
				#endif
			}
			else if (skeletonType == "leap-v2")
				throw logic_error("Not yet supported.");
			else if (skeletonType == "remote")
			{
				optional<RemoteSkeletonAuthority> remoteSkeletonAuthority;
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
					remoteSkeletonPassphraseV = "";

				remoteSkeletonAuthority.emplace
				(
					utf8_view(remoteSkeletonHostV),
					utf8_view(remoteSkeletonPassphraseV)
				);

				skeletonControllerFactory =
					[remoteSkeletonAuthority { move(*remoteSkeletonAuthority) }, remoteSkeletonUseTls]
					(SimulatorViewer *viewer)
					{
						return make_unique<RemoteSkeletonController>(remoteSkeletonAuthority, remoteSkeletonUseTls);
					};
			}

			if (viewerType == "desktop")
			{
				auto viewerDesktop =
					make_shared<DesktopViewer>
					(
						session.GetSdl3Window(), session.GetOgreWindow(), earth,
						move(rlCameraSet),
						move(skeletonControllerFactory)
					);
				viewerDesktop->SetPosition(0*m, Human::Height::cFemale5p, 0*m);
				viewer = viewerDesktop;

				viewer->AddLayer(make_shared<UiLayer>(root, Video::PixelImageEncoding::R8G8B8A8));
			}
			else if (viewerType == "openxr")
			{
				viewer =
					make_shared<OpenxrViewer>
					(
						session.GetSdl3Window(), session.GetOgreWindow(), earth,
						move(rlCameraSet),
						move(skeletonControllerFactory)
					);

				viewer->AddLayer(make_shared<UiLayer>(root, Video::PixelImageEncoding::R8G8B8A8));
			}
			else if (viewerType == "openvr")
			{
				#ifdef KROS_WITH_OPENVR
					viewer =
						make_shared<OpenvrViewer>
						(
							session.GetOgreWindow(), earth,
							move(rlCameraSet),
							move(skeletonControllerFactory)
						);

					viewer->AddLayer(make_shared<UiLayer>(root, Video::PixelImageEncoding::R8G8B8A8));
				#else
					throw invalid_argument("Kros not built with OpenVR support.");
				#endif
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
				
				//auto playground = make_shared<Playground>(earth, viewerSimulation.get());
				//playground->SetPosition(0, Human::Height::cFemale5p, 0);
				//root->AddChild(playground);
			}
		}
	);

	session.StartAndWaitForStop();
	return EXIT_SUCCESS;
}
