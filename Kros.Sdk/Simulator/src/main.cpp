#include <iostream>
#include <optional>
#include <string>

#include <absl/flags/flag.h>
#include <absl/flags/declare.h>
#include <boost/program_options.hpp>

#include <Kros/Aux/Graphics/Colors/IccProfile.hpp>
#include <Kros/Aux/Media/Nodes/Tee.hpp>
#include <Kros/Aux/Media/Sinks/NullSink.hpp>
#include <Kros/Aux/Media/Sources/V4lSource.hpp>
#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>
#include <Kros/Aux/Media/Video/Codecs/StereoCodec.hpp>
#include <Kros/Aux/Media/Video/Filters/StereoLabeler.hpp>
#include <Kros/Aux/Media/Video/Nodes/StereoSplitter.hpp>

#include <Kros/XrUi/XrUiSession.hpp>
#include <Kros/XrUi/Layers/RlLayer.hpp>
#include <Kros/XrUi/Layers/UiLayer.hpp>
#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/Metric.hpp>

#include "Kros/Sdk/Simulator/RlCameraSet.hpp"
#include "Kros/Sdk/Simulator/VirtualRoom.hpp"
#include "Kros/Sdk/Simulator/Controllers/MediapipeHandsController.hpp"
#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "Kros/Sdk/Simulator/Playgrounds/Playground.hpp"
#include "Kros/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Kros/Sdk/Simulator/Viewers/DesktopViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/OpenvrViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/OpenxrViewer.hpp"
#include "Kros/Sdk/Simulator/Viewers/CalibrationTool.hpp"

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
using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Playgrounds;
using namespace Kros::Sdk::Simulator::Viewers;

namespace
{
	bool TrySetFormats(V4lSource &source)
	{
		return false;
	}

	template <typename T0, typename... TR>
	bool TrySetFormats(V4lSource &source, const T0& format0, const TR&... formatsR)
	{
		if (source.TrySetFormat(format0))
			return true;
		else
			return TrySetFormats(source, formatsR...);
	}

	constexpr Video::IntraframeFormat::Frequency Fps(int32_t fps)
	{
		return Video::IntraframeFormat::Frequency::from_value(fps);
	}

	bool TrySetSupportedFormats(V4lSource &source, uint32_t width, uint32_t height, optional<Video::IntraframeFormat::Frequency> framerate)
	{
		if (framerate)
		{
			return
				TrySetFormats
				(
					source,
					Video::IntraframeFormat(Video::FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					Video::IntraframeFormat(Video::FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate)
				);
		}
		else
		{
			return
				TrySetFormats
				(
					source,
					Video::IntraframeFormat(Video::FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile())),
					Video::IntraframeFormat(Video::FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile())),
					Video::IntraframeFormat(Video::FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()))
				);
		}
	}

	bool TrySetSupportedFormats(V4lSource &source, optional<Video::IntraframeFormat::Frequency> framerate)
	{
		return
			TrySetSupportedFormats(source, 2560, 720, *framerate) or
			TrySetSupportedFormats(source, 1920, 1080, *framerate) or
			TrySetSupportedFormats(source, 1280, 720, *framerate) or
			TrySetSupportedFormats(source, 612, 460, *framerate);
	}

	bool TrySetSupportedFormats(V4lSource &source)
	{
		return
			TrySetSupportedFormats(source, Fps(60)) or
			TrySetSupportedFormats(source, Fps(30)) or
			TrySetSupportedFormats(source, nullopt);
	}

	shared_ptr<SourcePin> CreateSourcePin(const path &devicePath)
	{
		const auto videoSourceV4l = make_shared<V4lSource>(path(string(devicePath)));

		if (!TrySetSupportedFormats(*videoSourceV4l))
			throw runtime_error("Could not use any supported video format.");

		auto autoExposureControl = videoSourceV4l->GetAutoExposureControl();
		auto exposureControl = videoSourceV4l->GetExposureControl();
		auto gainControl = videoSourceV4l->GetGainControl();

		if (autoExposureControl and exposureControl and gainControl)
		{
			autoExposureControl->SetValue(false);
			exposureControl->SetValue((1/60.0) * si::seconds);
			gainControl->SetValue(1);
		}
		else if (!autoExposureControl and !exposureControl and gainControl)
			gainControl->SetValue(4);

		return make_shared<OpencvCodec>()->Connect(videoSourceV4l);
	}

	template <typename T>
	optional<T> try_get_as(const bp::variables_map &varMap, const string &name)
	{
		if (varMap.count(name))
			return varMap[name].as<T>();
		else
			return nullopt;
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
					path("config/ArCameraSet.xml"),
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

			return make_unique<CameraInfo>(CreateSourcePin(path(string(*devicePath))), orientation, profilePath ? CameraProfile(path(*profilePath)) : CameraProfile());
		}
		else
			return nullptr;
	}

	unique_ptr<CameraSetInfo> MakeStereoCameraSetInfo
	(
		const utf8 &stereoDevicePath,
		const optional<string_view> &leftProfilePath,
		const optional<string_view> &rightProfilePath,
		bool useSetCalibrationFile
	)
	{
		auto sourcePins =
			make_shared<StereoSplitter>(StereoChannelSet::Stereo)->Connect
			(
				make_shared<StereoCodec>(StereoEncoding::GetSeparateImageEncoding(StereoChannelSet::Stereo))->Connect
				(
					make_shared<StereoLabeler>(ImageStereoEncoding::SideBySideLeftRight)->Connect
					(
						CreateSourcePin(path(string(stereoDevicePath)))
					)
				)
			);

		const auto &leftSourcePin = sourcePins.at(StereoChannel::Left);
		const auto &rightSourcePin = sourcePins.at(StereoChannel::Right);
		//const auto tee = make_shared<Tee>(2);
		//const auto &teeSources = tee->Connect(rightSourcePin);

		//const auto nullSink = make_shared<NullSink>();
		//nullSink->Connect(leftSourcePin);
		//nullSink->Connect(rightSourcePin);

		if (useSetCalibrationFile)
		{
			return
				make_unique<CameraSetInfo>(CameraSetInfo::CreateFromZedConfig("config/Ar-Zed.conf", leftSourcePin, rightSourcePin));
		}
		else
		{
			return
				MakeCameraSetInfo
				(
					nullptr,
					make_unique<CameraInfo>
					(
						leftSourcePin,
						CameraOrientation::Identity,
						leftProfilePath ? CameraProfile(path(*leftProfilePath)) : CameraProfile()
					),
					make_unique<CameraInfo>
					(
						rightSourcePin,
						CameraOrientation::Identity,
						rightProfilePath ? CameraProfile(path(*rightProfilePath)) : CameraProfile()
					),
					//nullptr,
					//nullptr,
					useSetCalibrationFile
				);
		}
	}
}

#ifdef KROS_WITH_MEDIAPIPE
	// Messing with this flag is required to override MediaPipe's default graph file locations.
	ABSL_DECLARE_FLAG(std::string, resource_root_dir);
#endif

int main(int argc, char **argv)
{
	#ifdef KROS_WITH_MEDIAPIPE
		absl::SetFlag(&FLAGS_resource_root_dir, "data");
	#endif

	bp::options_description argVarsDesc("Command Line Options");

	argVarsDesc.add_options()
		("help,?", "Print Help Message")
		("viewer,v", bp::value<string>()->default_value("desktop"), "Which viewer type to use (\"desktop\", \"openxr\", \"openvr\", or \"tool\").")
		("room,r", "Have a virtual room.")
		("rl-optics", bp::value<string>()->default_value("fallback"), "Which type of optics configuration to use (\"opencv\", \"stereolabs\", \"fallback\").")
		("rl-stereo", bp::value<string>(), "Device path to Stereo (side-by-side) RL (real life) camera.")
		("rl-mono", bp::value<string>(), "Device path to Mono RL (real life) camera.")
		("ar-defaultprofiles,adp", "Use default camera and camera set profiles for AR Cameras.")
		("ar-mono,arm", bp::value<string>(), "Path to Mono AR Camera device.")
		("ar-left,arl", bp::value<string>(), "Path to Left AR Camera device.")
		("ar-right,arr", bp::value<string>(), "Path to Right AR Camera device.")
		("ar-stereo,ars", bp::value<string>(), "Path to Stereo (side-by-side) AR Camera device.")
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

	optional<string> rlCameraStereo = try_get_as<string>(argVars, "rl-stereo");
	optional<string> rlCameraCenter = try_get_as<string>(argVars, "rl-mono");

	optional<utf8> arCameraMonoPath = try_get_as<string>(argVars, "ar-mono");
	optional<utf8> arCameraLeftPath = try_get_as<string>(argVars, "ar-left");
	optional<utf8> arCameraRightPath = try_get_as<string>(argVars, "ar-right");
	optional<utf8> arCameraStereoPath = try_get_as<string>(argVars, "ar-stereo");
	int arCameraMonoAngle = argVars["ar-mono-angle"].as<int>();
	int arCameraLeftAngle = argVars["ar-left-angle"].as<int>();
	int arCameraRightAngle = argVars["ar-right-angle"].as<int>();

	utf8 skeletonType = argVars["skeleton"].as<string>();
	optional<utf8> remoteSkeletonHost = try_get_as<string>(argVars, "rs-host");
	optional<utf8> remoteSkeletonPassphrase = try_get_as<string>(argVars, "rs-passphrase");

	optional<RlCameraSet> rlCameraSet;

	if (rlCameraStereo)
	{
		if (rlCameraCenter)
		{
			cerr << "Can't have both a stereo camera device path and a mono camera device path." << endl;
			return EXIT_FAILURE;
		}
		else
			rlCameraSet = RlCameraSet::FromStereo(*rlCameraStereo, rlCameraOpticsType);
		
	}
	else if (rlCameraCenter)
		rlCameraSet = RlCameraSet::FromMono(*rlCameraCenter, rlCameraOpticsType);

	const auto isTool = (viewerType == "tool");
	bool arUseDefaultProfiles = argVars.count("ar-defaultprofiles") or (isTool and !(arCameraLeftPath and arCameraRightPath));

	unique_ptr<CameraSetInfo> arCameraSetInfo;
	
	if (arCameraStereoPath)
	{
		if (arUseDefaultProfiles)
			arCameraSetInfo = MakeStereoCameraSetInfo(*arCameraStereoPath, nullopt, nullopt, !arUseDefaultProfiles);
		else
			arCameraSetInfo = MakeStereoCameraSetInfo(*arCameraStereoPath, "config/ArCamera-Left.xml", "config/ArCamera-Right.xml", !arUseDefaultProfiles);
	}
	else
	{
		unique_ptr<CameraInfo> arMonoInfo;
		unique_ptr<CameraInfo> arLeftInfo;
		unique_ptr<CameraInfo> arRightInfo;

		if (arUseDefaultProfiles)
		{
			arMonoInfo = MakeCameraInfo(arCameraMonoPath, arCameraMonoAngle, nullopt);
			arLeftInfo = MakeCameraInfo(arCameraLeftPath, arCameraLeftAngle, nullopt);
			arRightInfo = MakeCameraInfo(arCameraRightPath, arCameraRightAngle, nullopt);
		}
		else
		{
			arMonoInfo = MakeCameraInfo(arCameraMonoPath, arCameraMonoAngle, "config/ArCamera-Mono.xml");
			arLeftInfo = MakeCameraInfo(arCameraLeftPath, arCameraLeftAngle, "config/ArCamera-Left.xml");
			arRightInfo = MakeCameraInfo(arCameraRightPath, arCameraRightAngle, "config/ArCamera-Right.xml");
		}

		// Only bother reading a config file and creating a camera set if there are any cameras.
		if (arMonoInfo or arLeftInfo or arRightInfo)
		{
			arCameraSetInfo =
				MakeCameraSetInfo
				(
					move(arMonoInfo),
					move(arLeftInfo),
					move(arRightInfo),
					!arUseDefaultProfiles
				);
		}
	}

	XrUiSession session;

	session.BeginInvokeOnUiThread
	(
		[
			&session,
			viewerType { move(viewerType) },
			hasVirtualRoom,
			rlCameraSet { move(rlCameraSet) },
			arCameraSetInfo { move(arCameraSetInfo) },
			skeletonType,
			remoteSkeletonHost,
			remoteSkeletonPassphrase,
			arUseDefaultProfiles
		]
		() mutable -> void
		{
			const auto &root = session.GetRoot();
			const auto &earth = session.GetEarth();

			shared_ptr<Viewer> viewer;

			unique_ptr<ArCameraSet> arCameraSet;

			if (arCameraSetInfo)
				arCameraSet = make_unique<ArCameraSet>(make_unique<CameraSetInfo>(*arCameraSetInfo));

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
				{
					cout << "Remote Skeleton Passphrase: " << flush;
					cin >> remoteSkeletonPassphraseV;
				}

				remoteSkeletonAuthority.emplace
				(
					utf8_view(remoteSkeletonHostV),
					utf8_view(remoteSkeletonPassphraseV)
				);

				skeletonControllerFactory =
					[remoteSkeletonAuthority { move(*remoteSkeletonAuthority) }](SimulatorViewer *viewer)
					{
						return make_unique<RemoteSkeletonController>(remoteSkeletonAuthority);
					};
			}

			if (viewerType == "desktop")
			{
				auto viewerDesktop =
					make_shared<DesktopViewer>
					(
						session.GetWindow(), session.GetInputManager(), earth,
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
						session.GetWindow(), earth,
						move(rlCameraSet),
						move(skeletonControllerFactory)
					);

				viewer->AddLayer(make_shared<UiLayer>(root, Video::PixelImageEncoding::R8G8B8A8));
			}
			else if (viewerType == "openvr")
			{
				// TODO: Layer-based Rendering for OpenVR.

				#ifdef KROS_WITH_OPENVR
					viewer =
						make_shared<OpenvrViewer>
						(
							session.GetWindow(), earth,
							move(arCameraSet),
							move(skeletonControllerFactory)
						);
				#else
					throw invalid_argument("Kros not built with OpenVR support.");
				#endif
			}
			else if (viewerType == "tool")
			{
				// TODO: Layer-based Rendering for Calibration Tool... or deprecate it in favor of a Calibration App.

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
				
				//auto playground = make_shared<Playground>(earth, viewerSimulation.get());
				//playground->SetPosition(0, Human::Height::cFemale5p, 0);
				//root->AddChild(playground);
			}
		}
	);

	session.StartAndWaitForStop();
	return EXIT_SUCCESS;
}
