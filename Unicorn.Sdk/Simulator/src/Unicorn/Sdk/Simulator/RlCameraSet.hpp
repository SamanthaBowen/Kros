#ifndef Unicorn_Sdk_Simulator_RlCameraSet_hpp
#define Unicorn_Sdk_Simulator_RlCameraSet_hpp

#include <Unicorn/Aux/Media/SourcePin.hpp>
#include <Unicorn/Aux/Media/Video/Optics/FrameOpticalState.hpp>

namespace Unicorn::Sdk::Simulator
{
	//! \brief Represents a set of Real Life (RL) camera video streams for displaying real life.
	class RlCameraSet
	{
		public:
			enum class OpticsConfigType
			{
				Fallback,
				Opencv,
				Stereolabs,
			};

			static RlCameraSet FromSeparate
			(
				std::optional<std::string> centerDevicePath,
				std::optional<std::string> leftDevicePath,
				std::optional<std::string> rightDevicePath,
				OpticsConfigType opticsConfigType
			);

			static RlCameraSet FromMono(std::string centerDevicePath, OpticsConfigType opticsConfigType);
			static RlCameraSet FromStereo(std::string stereoDevicePath, OpticsConfigType opticsConfigType);

			std::shared_ptr<Aux::Media::SourcePin> &&GetSource() &&;
			Aux::Media::Video::Optics::FrameOpticalState &&GetOptics() &&;
		private:
			std::shared_ptr<Aux::Media::SourcePin> mSource;
			Aux::Media::Video::Optics::FrameOpticalState mOptics;

			RlCameraSet(std::shared_ptr<Aux::Media::SourcePin> &&source, Aux::Media::Video::Optics::FrameOpticalState &&optics);
	};

	inline std::shared_ptr<Aux::Media::SourcePin> &&RlCameraSet::GetSource() &&
	{
		return std::move(mSource);
	}

	inline Aux::Media::Video::Optics::FrameOpticalState &&RlCameraSet::GetOptics() &&
	{
		return std::move(mOptics);
	}
}

#endif
