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

struct LayerViewImage::Impl
{
	shared_ptr<Ogre::GL3PlusTexture> Texture;
	XrUi::Pose Pose;
	Fov Fov;
	quantity<si::length> ApproximateDepth;
	vec<size_t, 2> Resolution;

	Impl
	(
		shared_ptr<Ogre::GL3PlusTexture> texture,
		XrUi::Pose pose, const struct Fov &fov, quantity<si::length> approximateDepth, vec<size_t, 2> resolution
	) :
		Texture(move(texture)),
		Pose(pose),
		Fov(fov),
		ApproximateDepth(approximateDepth),
		Resolution(resolution)
	{
	}

	Impl(shared_ptr<Ogre::GL3PlusTexture> texture, XrUi::Pose pose, const struct Fov &fov, quantity<si::length> approximateDepth) :
		Texture(move(texture)),
		Pose(pose),
		Fov(fov),
		ApproximateDepth(approximateDepth),
		Resolution({ Texture->getWidth(), Texture->getHeight() })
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
	const Pose &pose, const Fov &fov, quantity<si::length> approximateDepth, vec<size_t, 2> resolution, shared_ptr<Ogre::GL3PlusTexture> texture
) :
	mImpl(make_unique<Impl>(move(texture), pose, fov, approximateDepth, resolution))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, quantity<si::length> approximateDepth, shared_ptr<Ogre::GL3PlusTexture> texture) :
	mImpl(make_unique<Impl>(move(texture), pose, fov, approximateDepth))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, vec<size_t, 2> resolution, shared_ptr<Ogre::GL3PlusTexture> texture) :
	LayerViewImage(pose, fov, InfiniteLength, resolution, move(texture))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, shared_ptr<Ogre::GL3PlusTexture> texture) :
	LayerViewImage(pose, fov, InfiniteLength, move(texture))
{
}

LayerViewImage::LayerViewImage(const Fov &fov, vec<size_t, 2> resolution, shared_ptr<Ogre::GL3PlusTexture> texture) :
	LayerViewImage(Pose(), fov, resolution, move(texture))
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
	return ToKros(mImpl->Texture->getFormat());
}

std::shared_ptr<Ogre::GL3PlusTexture> LayerViewImage::GetTexture() const
{
	return mImpl->Texture;
}
