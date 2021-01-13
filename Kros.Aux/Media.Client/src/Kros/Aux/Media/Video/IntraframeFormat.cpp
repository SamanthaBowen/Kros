#include "IntraframeFormat.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

IntraframeFormat::IntraframeFormat(const poly_flyweight<FrameFormat> &frameFormat, optional<Frequency> nominalFramerate) :
	VideoFormat({ frameFormat }),
	mFrameFormat(frameFormat),
	mFramerateNominal(nominalFramerate)
{
}
