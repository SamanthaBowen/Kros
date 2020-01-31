#include "StereoChannel.hpp"

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media::Video;

enum_set<StereoChannel> StereoChannelSet::Mono		{ StereoChannel::Center };
enum_set<StereoChannel> StereoChannelSet::Stereo	{ StereoChannel::Left, StereoChannel::Right };
