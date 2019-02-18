#include "Buffer.hpp"

using namespace std;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Buffer::Plane::Plane(const BufferFormat::PlaneFormat &format) :
	mData(new byte[format.MaxDataSize]),
	mDataMaxSize(format.MaxDataSize)
{
}

Buffer::Buffer(const BufferFormat &format) :
	mFormat(format)
{
	const auto &planeFormats = mFormat.GetPlanes();

	mPlanes.reserve(planeFormats.size());

	for (const auto &planeFormat : planeFormats)
		mPlanes.emplace_back(planeFormat);
}
