#ifndef Unicorn_Aux_Media_Video_Optics_FrameOpticalState_hpp
#define Unicorn_Aux_Media_Video_Optics_FrameOpticalState_hpp

#include <unordered_map>
#include <vector>
#include <Unicorn/Utils/enum_set.hpp>

#include "Unicorn/Aux/Media/Video/StereoChannel.hpp"
#include "OpticalView.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	//! \brief Represents the overall optical state of a Frame.
	class FrameOpticalState
	{
		public:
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
		private:
			Utils::enum_set<StereoChannel> mChannels;
			std::vector<OpticalView> mViews;

			FrameOpticalState() = default;
	};
}

#endif
