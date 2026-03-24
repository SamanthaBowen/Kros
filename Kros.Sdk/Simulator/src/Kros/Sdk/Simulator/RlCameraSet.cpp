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

#include "RlCameraSet.hpp"

#include <Kros/Aux/Media/Filters/Queue.hpp>
#include <Kros/Aux/Media/Sources/V4lSource.hpp>
#include <Kros/Aux/Media/Video/IntraframeFormat.hpp>
#include <Kros/Aux/Media/Video/Codecs/OpencvCodec.hpp>
#include <Kros/Aux/Media/Video/Codecs/StereoCodec.hpp>
#include <Kros/Aux/Media/Video/Filters/StereoLabeler.hpp>

using namespace std;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Filters;
using namespace Kros::Aux::Media::Sources;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Codecs;
using namespace Kros::Aux::Media::Video::Filters;
using namespace Kros::Aux::Media::Video::Optics;
using namespace Kros::Sdk::Simulator;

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

	constexpr IntraframeFormat::Frequency Fps(int32_t fps)
	{
		return IntraframeFormat::Frequency::from_value(fps);
	}

	bool TrySetSupportedFormats(V4lSource &source, uint32_t width, uint32_t height, optional<IntraframeFormat::Frequency> framerate)
	{
		if (framerate)
		{
			return
				TrySetFormats
				(
					source,
					IntraframeFormat(FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					IntraframeFormat(FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate),
					IntraframeFormat(FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()), *framerate)
				);
		}
		else
		{
			return
				TrySetFormats
				(
					source,
					IntraframeFormat(FrameFormat::GetYuyvFormat({ width, height }, IccProfile::GetSrgbProfile())),
					IntraframeFormat(FrameFormat::GetUyvyFormat({ width, height }, IccProfile::GetSrgbProfile())),
					IntraframeFormat(FrameFormat::GetMjpegFormat({ width, height }, IccProfile::GetSrgbProfile()))
				);
		}
	}

	bool TrySetSupportedFormats(V4lSource &source, optional<IntraframeFormat::Frequency> framerate)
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

	shared_ptr<SourcePin> OpenSource(const string& devicePath, optional<IntraframeFormat::Frequency> framerate)
	{
		auto videoSourceV4l = make_shared<V4lSource>(devicePath);

		if (framerate)
		{
			if (!TrySetSupportedFormats(*videoSourceV4l, *framerate))
				throw runtime_error("Could not use any supported video format.");
		}
		else
		{
			if (!TrySetSupportedFormats(*videoSourceV4l))
				throw runtime_error("Could not use any supported video format.");
		}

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

		return make_shared<OpencvCodec>()->Connect(make_shared<Queue>(4)->Connect(videoSourceV4l));
	}

	shared_ptr<SourcePin> MakeStereo(shared_ptr<SourcePin> &&source)
	{
		return
			make_shared<StereoCodec>(StereoEncoding::GetSeparateImageEncoding(StereoChannelSet::Stereo))->Connect
			(
				make_shared<StereoLabeler>(ImageStereoEncoding::SideBySideLeftRight)->Connect
				(
					move(source)
				)
			);
	}
}

RlCameraSet RlCameraSet::FromSeparate
(
	shared_ptr<SourcePin> centerSource, shared_ptr<SourcePin> leftSource, shared_ptr<SourcePin> rightSource,
	OpticsConfigType opticsConfigType
)
{
	optional<FrameOpticalState> optics;

	switch (opticsConfigType)
	{
		case OpticsConfigType::Fallback:
		{
			unordered_map<StereoChannel, OpticalView> views;

			if (centerSource)
			{
				views.emplace
				(
					piecewise_construct,
					forward_as_tuple(StereoChannel::Center),
					forward_as_tuple(Pose(), ViewOpticalState::GetFallbackRectilinearState())
				);
			}
			if (leftSource or rightSource)
				throw logic_error("Fallback Optics can not be used with Stereo.");

			optics = FrameOpticalState(move(views));
		}
			break;
		case OpticsConfigType::Opencv:
		{
			unordered_map<StereoChannel, OpticalView> views;

			if (centerSource)
			{
				views.emplace
				(
					piecewise_construct,
					forward_as_tuple(StereoChannel::Center),
					forward_as_tuple(Pose(), ViewOpticalState::FromOpencvCalibrationFile("config/RlCamera-Opencv-Center.xml"))
				);
			}
			if (leftSource or rightSource)
				throw logic_error("Internal Kros Error: OpenCV Stereo Calibration file not yet supported.");

			optics = FrameOpticalState(move(views));
		}
			break;
		case OpticsConfigType::Stereolabs:
			if (!centerSource and leftSource and rightSource)
				optics = FrameOpticalState::FromStereolabsConfigFile("config/RlCamera-Stereolabs.conf");
			else
				throw logic_error("When using a Stereolabs calibration file, there must be and must only be a Left and Right camera.");
			break;
	}

	if (!optics)
		throw logic_error("Invalid Optics Config Type.");

	if (centerSource and !leftSource and !rightSource)
		return RlCameraSet(move(centerSource), move(*optics));
	else
	{
		// TODO: Combine separate stereo sources into a single stereo source.
		throw logic_error("Internal Kros Error: Combining video streams into one stereo stream is not yet supported.");
	}
}

RlCameraSet RlCameraSet::FromSeparate
(
	optional<string> centerDevicePath, optional<string> leftDevicePath, optional<string> rightDevicePath,
	OpticsConfigType opticsConfigType, optional<Frequency> framerate
)
{
	shared_ptr<SourcePin> centerSource;
	shared_ptr<SourcePin> leftSource;
	shared_ptr<SourcePin> rightSource;

	if (centerDevicePath)
		centerSource = OpenSource(*centerDevicePath, framerate);
	if (leftDevicePath)
		leftSource = OpenSource(*leftDevicePath, framerate);
	if (rightDevicePath)
		rightSource = OpenSource(*rightDevicePath, framerate);

	return FromSeparate(move(centerSource), move(leftSource), move(rightSource), opticsConfigType);
}

RlCameraSet RlCameraSet::FromMono(std::string centerDevicePath, OpticsConfigType opticsConfigType, optional<Frequency> framerate)
{
	return FromSeparate(move(centerDevicePath), nullopt, nullopt, opticsConfigType, framerate);
}

RlCameraSet RlCameraSet::FromStereo(string stereoDevicePath, OpticsConfigType opticsConfigType, optional<Frequency> framerate)
{
	optional<FrameOpticalState> optics;

	switch (opticsConfigType)
	{
		case OpticsConfigType::Fallback:
			throw logic_error("Fallback Optics can not be used with Stereo.");
			break;
		case OpticsConfigType::Opencv:
			throw logic_error("Internal Kros Error: OpenCV Stereo Calibration file not yet supported.");
			break;
		case OpticsConfigType::Stereolabs:
			optics = FrameOpticalState::FromStereolabsConfigFile("config/RlCamera-Stereolabs.conf");
			break;
	}

	if (!optics)
		throw logic_error("Invalid Optics Config Type.");

	return RlCameraSet(MakeStereo(OpenSource(stereoDevicePath, framerate)), move(*optics));
}

RlCameraSet::RlCameraSet(shared_ptr<SourcePin> &&source, FrameOpticalState &&optics) :
	mSource(move(source)),
	mOptics(move(optics))
{
}
