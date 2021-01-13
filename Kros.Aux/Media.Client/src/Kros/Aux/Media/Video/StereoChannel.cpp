#include "StereoChannel.hpp"

using namespace Kros::Utils;
using namespace Kros::Aux::Media::Video;

enum_set<StereoChannel> StereoChannelSet::Mono		{ StereoChannel::Center };
enum_set<StereoChannel> StereoChannelSet::Stereo	{ StereoChannel::Left, StereoChannel::Right };
