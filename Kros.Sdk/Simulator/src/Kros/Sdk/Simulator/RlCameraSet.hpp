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

#ifndef Kros_Sdk_Simulator_RlCameraSet_hpp
#define Kros_Sdk_Simulator_RlCameraSet_hpp

#include <boost/rational.hpp>
#include <boost/units/systems/si/frequency.hpp>
#include <Kros/Aux/Media/SourcePin.hpp>
#include <Kros/Aux/Media/Video/Optics/FrameOpticalState.hpp>

namespace Kros::Sdk::Simulator
{
	//! \brief Represents a set of Real Life (RL) camera video streams for displaying real life.
	class RlCameraSet
	{
		public:
			using Frequency = boost::units::quantity<boost::units::si::frequency, boost::rational<int32_t>>;

			enum class OpticsConfigType
			{
				Fallback,
				Opencv,
				Stereolabs,
			};

			static RlCameraSet FromSeparate
			(
				std::shared_ptr<Aux::Media::SourcePin> centerSource,
				std::shared_ptr<Aux::Media::SourcePin> leftSource,
				std::shared_ptr<Aux::Media::SourcePin> rightSource,
				OpticsConfigType opticsConfigType
			);

			static RlCameraSet FromSeparate
			(
				std::optional<std::string> centerDevicePath,
				std::optional<std::string> leftDevicePath,
				std::optional<std::string> rightDevicePath,
				OpticsConfigType opticsConfigType,
				std::optional<Frequency> framerate
			);

			static RlCameraSet FromMono(std::string centerDevicePath, OpticsConfigType opticsConfigType, std::optional<Frequency> framerate);
			static RlCameraSet FromStereo(std::string stereoDevicePath, OpticsConfigType opticsConfigType, std::optional<Frequency> framerate);

			std::shared_ptr<Aux::Media::SourcePin>&& GetSource() &&;
			Aux::Media::Video::Optics::FrameOpticalState& GetOptics() &;
			Aux::Media::Video::Optics::FrameOpticalState&& GetOptics() &&;
		private:
			std::shared_ptr<Aux::Media::SourcePin> mSource;
			Aux::Media::Video::Optics::FrameOpticalState mOptics;

			RlCameraSet(std::shared_ptr<Aux::Media::SourcePin> &&source, Aux::Media::Video::Optics::FrameOpticalState &&optics);
	};

	inline std::shared_ptr<Aux::Media::SourcePin>&& RlCameraSet::GetSource() &&
	{
		return std::move(mSource);
	}

	inline Aux::Media::Video::Optics::FrameOpticalState& RlCameraSet::GetOptics() &
	{
		return mOptics;
	}

	inline Aux::Media::Video::Optics::FrameOpticalState&& RlCameraSet::GetOptics() &&
	{
		return std::move(mOptics);
	}
}

#endif
