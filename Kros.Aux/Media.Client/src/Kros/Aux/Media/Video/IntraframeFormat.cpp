#include "IntraframeFormat.hpp"

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Aux::Media;
using namespace Kros::Aux::Media::Video;

IntraframeFormat::IntraframeFormat(const poly_flyweight<FrameFormat> &frameFormat, optional<Frequency> nominalFramerate) :
	VideoFormat({ frameFormat }),
	mFrameFormat(frameFormat),
	mFramerateNominal(nominalFramerate)
{
}
