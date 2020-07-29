#include "FrameOpticsState.hpp"

#include <stdexcept>

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Aux::Media::Video;
using namespace Unicorn::Aux::Media::Video::Optics;

FrameOpticsState::FrameOpticsState(const unordered_map<StereoChannel, OpticalView> &views)
{
	for (const auto &view : views)
		mChannels.insert(view.first);

	for (const auto channel : mChannels)
		mViews.push_back(views.at(channel));
}

FrameOpticsState::FrameOpticsState(unordered_map<StereoChannel, OpticalView> &&views)
{
	for (const auto &view : views)
		mChannels.insert(view.first);

	for (const auto channel : mChannels)
		mViews.push_back(move(views.at(channel)));

	views.clear();
}

enum_set<StereoChannel> FrameOpticsState::GetChannels() const
{
	return mChannels;
}

const OpticalView &FrameOpticsState::GetView(StereoChannel channel) const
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
