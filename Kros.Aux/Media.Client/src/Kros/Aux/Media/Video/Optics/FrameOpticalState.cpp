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

#include "FrameOpticalState.hpp"

#include <stdexcept>
#include <string_view>

#include <Kros/Utils/Geometry/Plane.hpp>

#include <INIReader.h>

using namespace std;
using namespace std::filesystem;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;
using namespace Kros::Aux::Media::Video;
using namespace Kros::Aux::Media::Video::Optics;

FrameOpticalState FrameOpticalState::GetEmpty()
{
	return FrameOpticalState();
}

namespace
{
	enum class StereolabsResolutionId
	{
		_2K,	// 2K:							Probably 2208x1242 according to the Zed M datasheet.
		Fhd,	// FHD (Full High Definition):	1920x1080
		Hd,		// HD (High Definition):		1280x720
		Vga,	// VGA (Video Graphics Array):	640x480
	};

	constexpr vec<size_t, 2> GetResolution(StereolabsResolutionId id)
	{
		switch (id)
		{
			case StereolabsResolutionId::_2K:
				return vec<size_t, 2> { 2208, 1242 };
			case StereolabsResolutionId::Fhd:
				return vec<size_t, 2> { 1920, 1080 };
			case StereolabsResolutionId::Hd:
				return vec<size_t, 2> { 1280, 720 };
			case StereolabsResolutionId::Vga:
				return vec<size_t, 2> { 640, 480 };
		}
	}

	string ToString(StereolabsResolutionId id)
	{
		switch (id)
		{
			case StereolabsResolutionId::_2K:
				return "2K";
			case StereolabsResolutionId::Fhd:
				return "FHD";
			case StereolabsResolutionId::Hd:
				return "HD";
			case StereolabsResolutionId::Vga:
				return "VGA";
		}
	}

	ViewOpticalState StereolabsViewOpticalState(const INIReader &configReader, StereoChannel channel, StereolabsResolutionId resolutionId)
	{
		constexpr auto mm = 0.001 * si::meters;

		const auto resolution = GetResolution(resolutionId);

		string cameraName;

		switch (channel)
		{
			case StereoChannel::Center:
				throw invalid_argument("This function does not support Stereolab cameras with center channel.");
			case StereoChannel::Left:
				cameraName = "LEFT_CAM_"s + ToString(resolutionId);
			case StereoChannel::Right:
				cameraName = "RIGHT_CAM_"s + ToString(resolutionId);
		}

		const auto fx = configReader.GetReal(cameraName, "fx", 1.0) / X(resolution);
		const auto fy = configReader.GetReal(cameraName, "fy", 1.0) / Y(resolution);
		const auto cx = configReader.GetReal(cameraName, "cx", 0.0) / X(resolution);
		const auto cy = configReader.GetReal(cameraName, "cy", 0.0) / Y(resolution);
		const auto k1 = configReader.GetReal(cameraName, "k1", 0.0);
		const auto k2 = configReader.GetReal(cameraName, "k2", 0.0);
		const auto k3 = configReader.GetReal(cameraName, "k3", 0.0);
		const auto p1 = configReader.GetReal(cameraName, "p1", 0.0);
		const auto p2 = configReader.GetReal(cameraName, "p2", 0.0);

		return
			ViewOpticalState::GetRectilinearState
			(
				vec<double, 2> { fx, fy },
				vec<double, 2> { cx - 0.5, -cy + 0.5 },
				2.8 * mm,									// Stereolabs ZED M focal length according to datasheet.
				LensDistortion
				(
					LensRadialDistortion({ k1, k2, k3 }, {}),
					vec<double, 2> { p1, p2 }
				)
			);
	}
}

FrameOpticalState FrameOpticalState::FromStereolabsConfigFile(const path &filePath)
{
	constexpr auto mm = 0.001 * si::meter;
	constexpr auto resolutionId = StereolabsResolutionId::Fhd;

	const auto configReader = INIReader(string(filePath));

	// TODO: Extrinic Matrix is inverse of Camera Pose! Fix this both here and in Optics Corrector.

	// At least Baseline is in millimeters according to https://support.stereolabs.com/hc/en-us/articles/360007497173-What-is-the-calibration-file- .
	vec<quantity<si::length>, 3> translation;
	X(translation) = configReader.GetReal("STEREO", "Baseline", 0.0) * mm;
	Y(translation) = configReader.GetReal("STEREO", "TY", 0.0) * mm;
	Z(translation) = configReader.GetReal("STEREO", "TZ", 0.0) * mm;

	// Rodrigues
	vec<double, 3> r;
	X(r) = configReader.GetReal("STEREO", "RX_"s + ToString(resolutionId), 0.0);
	Y(r) = configReader.GetReal("STEREO", "CV_"s + ToString(resolutionId), 0.0);
	Z(r) = configReader.GetReal("STEREO", "RZ_"s + ToString(resolutionId), 0.0);
	const quat<double> rotation = rot_quat(normalized(r), mag(r));

	const vec<quantity<si::length>, 3> rightPosition = translation/2;
	const quat<double> rightOrientation = slerp(identity_quat<double>(), rotation, 0.5);

	Video::Optics::OpticalView leftView
	(
		Pose(-rightPosition, normalized(inverse(rightOrientation))),
		StereolabsViewOpticalState(configReader, StereoChannel::Left, resolutionId)
	);

	Video::Optics::OpticalView rightView
	(
		Pose(rightPosition, normalized(rightOrientation)),
		StereolabsViewOpticalState(configReader, StereoChannel::Right, resolutionId)
	);

	unordered_map<Video::StereoChannel, Video::Optics::OpticalView> views;
	views.emplace(Video::StereoChannel::Left, move(leftView));
	views.emplace(Video::StereoChannel::Right, move(rightView));

	return Video::Optics::FrameOpticalState(move(views));
}

FrameOpticalState::FrameOpticalState(const unordered_map<StereoChannel, OpticalView> &views)
{
	for (const auto &view : views)
		mChannels.insert(view.first);

	for (const auto channel : mChannels)
		mViews.push_back(views.at(channel));
}

FrameOpticalState::FrameOpticalState(unordered_map<StereoChannel, OpticalView> &&views)
{
	for (const auto &view : views)
		mChannels.insert(view.first);

	for (const auto channel : mChannels)
		mViews.push_back(move(views.at(channel)));

	views.clear();
}

enum_set<StereoChannel> FrameOpticalState::GetChannels() const
{
	return mChannels;
}

const OpticalView &FrameOpticalState::GetView(StereoChannel channel) const
{
	size_t i = 0;
	for (const auto candidate : mChannels)
	{
		if (candidate == channel)
			return mViews[i];

		++i;
	}

	throw invalid_argument("No view for specified channel.");
}

OpticalView &FrameOpticalState::GetView(StereoChannel channel)
{
	size_t i = 0;
	for (const auto candidate : mChannels)
	{
		if (candidate == channel)
			return mViews[i];

		++i;
	}

	throw invalid_argument("No view for specified channel.");
}

namespace
{
	using Length = quantity<si::length>;

	optional<vec<Length, 3>> GetNearestPoint(const Ray &ray0, const Ray &ray1)
	{
		const auto &dir0 = ray0.GetDirection();
		const auto &dir1 = ray1.GetDirection();
		const vec<double, 3> normal = cross(dir0, dir1);

		const auto plane0 = Plane(ray0.GetStart(), dir0, normal);
		const auto plane1 = Plane(ray1.GetStart(), dir1, normal);

		if (const auto p0 = plane0.GetIntersectionPoint(ray1))
		{
			if (const auto p1 = plane1.GetIntersectionPoint(ray0))
				return (*p0 + *p1)/2;
		}

		return nullopt;
	}
}

optional<vec<Length, 3>> FrameOpticalState::TryGetProjectionPoint(enum_map<StereoChannel, vec<double, 2>> normalizedImageCoordinates) const
{
	enum_map<StereoChannel, Ray> rays;

	for (const auto &imagePointByChannel : normalizedImageCoordinates)
	{
		const auto channel = imagePointByChannel.first;
		const auto &view = GetView(channel);

		rays.emplace(channel, view.GetProjectionRay(imagePointByChannel.second));
	}
	
	vec<Length, 3> point = { 0, 0, 0 };
	double totalWeight = 0;

	for (auto rayByChannelIter0 = rays.begin(); rayByChannelIter0 != rays.end(); ++rayByChannelIter0)
	{
		const auto &ray0 = rayByChannelIter0->second;

		auto rayByChannelIter1 = rayByChannelIter0;
		for (++rayByChannelIter1; rayByChannelIter1 != rays.end(); ++rayByChannelIter1)
		{
			const auto &ray1 = rayByChannelIter1->second;
			const double weight = abs(dot(ray0.GetDirection(), ray1.GetDirection()));

			if (const auto nearestPoint = GetNearestPoint(ray0, ray1))
			{
				point += weight * *nearestPoint;
				totalWeight += weight;
			}
		}
	}

	if (totalWeight == 0.0)
		return nullopt;
	else
	{
		return point / totalWeight;
	}
}
