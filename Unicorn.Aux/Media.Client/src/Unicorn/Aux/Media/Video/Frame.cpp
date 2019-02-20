#include "Frame.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Frame::Frame(Frame &&other) :
	mFormat(move(other.mFormat)),
	mBuffer(move(other.mBuffer))
{
}

Frame::Frame(const poly_flyweight<Format> &format) :
	mFormat(format),
	mBuffer(format.get().GetBufferFormat())
{
}
