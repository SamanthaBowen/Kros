#include "Frame.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Frame::Frame(const Frame &other) :
	mFormat(other.mFormat),
	mImage(other.mImage)
{
}

Frame::Frame(Frame &&other) :
	mFormat(move(other.mFormat)),
	mImage(move(other.mImage))
{
}

Frame::Frame(const poly_flyweight<Format> &format) :
	mFormat(format),
	mImage(format.get().GetImageFormat())
{
}

Frame &Frame::operator =(const Frame &frame)
{
	mFormat = frame.mFormat;
	mImage = frame.mImage;
	Message::operator =((Message &)frame);
	return *this;
}

Frame &Frame::operator =(Frame &&frame)
{
	mFormat = move(frame.mFormat);
	mImage = move(frame.mImage);
	Message::operator =((Message &)frame);
	return *this;
}
