#include "Buffer.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Buffer::Plane::Plane(Plane &&other) :
	mMemory(move(other.mMemory)),
	mDataSize(exchange(other.mDataSize, 0))
{
}

Buffer::Plane::Plane(const BufferFormat::PlaneFormat &format) :
	mDataSize(0)
{
}

void Buffer::Plane::InitializeData(size_t dataMaxSize)
{
	mMemory.initialize(dataMaxSize);
}

void Buffer::Plane::InitializeData(detail::Memory &&memory)
{
	mMemory = move(memory);
}

Buffer::Buffer(const BufferFormat &format) :
	mFormat(format)
{
	const auto &planeFormats = mFormat.GetPlanes();

	mPlanes.reserve(planeFormats.size());

	for (const auto &planeFormat : planeFormats)
		mPlanes.emplace_back(planeFormat);
}
