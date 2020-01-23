#include "StereoFormat.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

const StereoFormat Unicorn::Aux::Media::Video::StereoFormat::Mono = StereoFormat({ StereoChannel::Center });
const StereoFormat Unicorn::Aux::Media::Video::StereoFormat::Stereo = StereoFormat({ StereoChannel::Left, StereoChannel::Right });
