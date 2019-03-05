#include "Frame.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Frame::Frame(const Frame &other) :
	mFormat(other.mFormat),
	mBuffer(other.mBuffer)
{
}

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

Frame &Frame::operator =(const Frame &frame)
{
	mFormat = frame.mFormat;
	mBuffer = frame.mBuffer;
	Message::operator =((Message &)frame);
	return *this;
}

Frame &Frame::operator =(Frame &&frame)
{
	mFormat = move(frame.mFormat);
	mBuffer = move(frame.mBuffer);
	Message::operator =((Message &)frame);
	return *this;
}
