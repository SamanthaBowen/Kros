#ifndef Unicorn_Aux_Media_Video_Optics_FrameOpticsState_hpp
#define Unicorn_Aux_Media_Video_Optics_FrameOpticsState_hpp

#include <unordered_map>
#include <vector>
#include <Unicorn/Utils/enum_set.hpp>

#include "Unicorn/Aux/Media/Video/StereoChannel.hpp"
#include "OpticalView.hpp"

namespace Unicorn::Aux::Media::Video::Optics
{
	class FrameOpticsState
	{
		public:
			FrameOpticsState(const std::unordered_map<StereoChannel, OpticalView> &views);
			FrameOpticsState(std::unordered_map<StereoChannel, OpticalView> &&views);

			Utils::enum_set<StereoChannel> GetChannels() const;
			const OpticalView &GetView(StereoChannel channel) const;
		private:
			Utils::enum_set<StereoChannel> mChannels;
			std::vector<OpticalView> mViews;
	};
}

#endif
