#include "LayerViewImage.hpp"

#include "detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;

struct LayerViewImage::Impl
{
	shared_ptr<Ogre::GL3PlusTexture> Texture;
	Xr::Pose Pose;
	Fov Fov;
	vec<size_t, 2> Resolution;

	Impl(managed_unique_ptr<Ogre::GL3PlusTexture> texture, Xr::Pose pose, const struct Fov &fov, vec<size_t, 2> resolution) :
		Texture(move(texture)),
		Pose(pose),
		Fov(fov),
		Resolution(resolution)
	{
	}

	Impl(managed_unique_ptr<Ogre::GL3PlusTexture> texture, Xr::Pose pose, const struct Fov &fov) :
		Texture(move(texture)),
		Pose(pose),
		Fov(fov),
		Resolution({ Texture->getWidth(), Texture->getHeight() })
	{
	}
};

LayerViewImage::LayerViewImage() :
	LayerViewImage(Pose(), Fov::Zero, { 0, 0 }, nullptr)
{
}

LayerViewImage::LayerViewImage(LayerViewImage &&other) :
	mImpl(move(other.mImpl))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, vec<size_t, 2> resolution, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
	mImpl(make_unique<Impl>(move(texture), pose, fov, resolution))
{
}

LayerViewImage::LayerViewImage(const Pose &pose, const Fov &fov, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
	mImpl(make_unique<Impl>(move(texture), pose, fov))
{
}

LayerViewImage::LayerViewImage(const Fov &fov, vec<size_t, 2> resolution, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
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

vec<size_t, 2> LayerViewImage::GetResolution() const
{
	return mImpl->Resolution;
}

Video::PixelImageEncoding LayerViewImage::GetEncoding() const
{
	return ToUnicorn(mImpl->Texture->getFormat());
}

std::shared_ptr<Ogre::GL3PlusTexture> LayerViewImage::GetTexture() const
{
	return mImpl->Texture;
}
