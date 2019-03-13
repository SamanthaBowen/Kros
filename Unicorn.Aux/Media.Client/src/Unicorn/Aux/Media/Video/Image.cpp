#include "Image.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;
using namespace Unicorn::Aux::Media::Video;

Image::Plane::Plane(const Plane &other) :
	Buffer(other.Buffer.size())
{
	copy(other.Buffer.data(), other.Buffer.data() + Buffer.size(), Buffer.data());
}

Image::Plane::Plane(Plane &&other) :
	Buffer(move(other.Buffer))
{
}

Image::Plane::Plane(const ImageFormat::PlaneFormat &format) :
	Buffer(0)
{
}

Image::Plane &Image::Plane::operator =(const Plane &rhs)
{
	Buffer = rhs.Buffer;
	return *this;
}

Image::Plane &Image::Plane::operator =(Plane &&rhs)
{
	Buffer = move(rhs.Buffer);
	return *this;
}

Image::Image(const ImageFormat &format) :
	mFormat(format)
{
	const auto &planeFormats = mFormat.GetPlanes();

	mPlanes.reserve(planeFormats.size());

	for (const auto &planeFormat : planeFormats)
		mPlanes.emplace_back(planeFormat);
}
