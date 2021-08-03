#ifndef Kros_Aux_Media_Video_Optics_FrameOpticalState_hpp
#define Kros_Aux_Media_Video_Optics_FrameOpticalState_hpp

#include <unordered_map>
#include <vector>
#include <Kros/Utils/enum_set.hpp>
#include <Kros/Utils/enum_map.hpp>

#include "Kros/Aux/Media/Video/StereoChannel.hpp"
#include "OpticalView.hpp"

namespace Kros::Aux::Media::Video::Optics
{
	//! \brief Represents the overall optical state of a Frame.
	class FrameOpticalState
	{
		public:
			using Length = boost::units::quantity<boost::units::si::length>;

			static FrameOpticalState GetEmpty();
			static FrameOpticalState FromStereolabsConfigFile(const std::filesystem::path &filePath);

			FrameOpticalState(const FrameOpticalState &other) = default;
			FrameOpticalState(FrameOpticalState &&other) = default;
			FrameOpticalState(const std::unordered_map<StereoChannel, OpticalView> &views);
			FrameOpticalState(std::unordered_map<StereoChannel, OpticalView> &&views);

			FrameOpticalState &operator =(const FrameOpticalState &rhs) = default;
			FrameOpticalState &operator =(FrameOpticalState &&rhs) = default;

			Utils::enum_set<StereoChannel> GetChannels() const;
			const OpticalView &GetView(StereoChannel channel) const;
			OpticalView &GetView(StereoChannel channel);

			std::optional<boost::qvm::vec<Length, 3>> TryGetProjectionPoint
			(
				Utils::enum_map<StereoChannel, boost::qvm::vec<double, 2>> normalizedImageCoordinates
			) const;
		private:
			Utils::enum_set<StereoChannel> mChannels;
			std::vector<OpticalView> mViews;

			FrameOpticalState() = default;
	};
}

#endif
