/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "LayerViewImage.hpp"

#include "detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils;
using namespace Kros::Utils::Geometry;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Scenes;

struct LayerViewImage::Impl
{
	ImageHandle Image;
	XrUi::Pose Pose;
	Fov Fov;
	quantity<si::length> ApproximateDepth;
	vec<size_t, 2> Resolution;

	Impl
	(
		ImageHandle image,
		XrUi::Pose pose, const struct Fov &fov, quantity<si::length> approximateDepth, vec<size_t, 2> resolution
	) :
		Image(move(image)),
		Pose(pose),
		Fov(fov),
		ApproximateDepth(approximateDepth),
		Resolution(resolution)
	{
	}

	Impl(ImageHandle image, XrUi::Pose pose, const struct Fov &fov, quantity<si::length> approximateDepth) :
		Image(move(image)),
		Pose(pose),
		Fov(fov),
		ApproximateDepth(approximateDepth),
		Resolution(XY(Image.GetFormat().Shape.Resolution))
	{
	}
};

namespace
{
	constexpr quantity<si::length> InfiniteLength = quantity<si::length>::from_value(numeric_limits<double>::infinity());
}

LayerViewImage::LayerViewImage() :
	LayerViewImage(Pose(), Fov::Zero, { 0, 0 }, nullptr)
{
}

LayerViewImage::LayerViewImage(LayerViewImage &&other) :
	mImpl(move(other.mImpl))
{
}

LayerViewImage::LayerViewImage
(
	const Pose &pose, const Fov &fov, quantity<si::length> approximateDepth, vec<size_t, 2> resolution, ImageHandle image
) :
	mImpl(make_unique<Impl>(move(image), pose, fov, approximateDepth, resolution))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, quantity<si::length> approximateDepth, ImageHandle image) :
	mImpl(make_unique<Impl>(move(image), pose, fov, approximateDepth))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, vec<size_t, 2> resolution, ImageHandle image) :
	LayerViewImage(pose, fov, InfiniteLength, resolution, move(image))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, ImageHandle image) :
	LayerViewImage(pose, fov, InfiniteLength, move(image))
{
}

LayerViewImage::LayerViewImage(const Fov &fov, vec<size_t, 2> resolution, ImageHandle image) :
	LayerViewImage(Pose(), fov, resolution, move(image))
{
}

LayerViewImage::~LayerViewImage()
{
}

LayerViewImage &LayerViewImage::operator =(LayerViewImage &&rhs)
{
	mImpl = move(rhs.mImpl);

	return *this;
}

const Pose &LayerViewImage::GetPose() const
{
	return mImpl->Pose;
}

const Fov &LayerViewImage::GetFov() const
{
	return mImpl->Fov;
}

quantity<si::length> LayerViewImage::GetApproximateDepth() const
{
	return mImpl->ApproximateDepth;
}

vec<size_t, 2> LayerViewImage::GetResolution() const
{
	return mImpl->Resolution;
}

Video::PixelImageEncoding LayerViewImage::GetEncoding() const
{
	return Video::PixelImageEncoding(mImpl->Image.GetFormat().PixelFormat);
}

ImageHandle LayerViewImage::GetImage() const
{
	return mImpl->Image;
}
