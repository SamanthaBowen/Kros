#include "LayerViewImage.hpp"

#include "detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Geometry;

struct LayerViewImage::Impl
{
	shared_ptr<Ogre::GL3PlusTexture> Texture;
	Fov Fov;
	vec<size_t, 2> Resolution;

	Impl(managed_unique_ptr<Ogre::GL3PlusTexture> texture, const struct Fov &fov, vec<size_t, 2> resolution) :
		Texture(move(texture)),
		Fov(fov),
		Resolution(resolution)
	{
	}
};

LayerViewImage::LayerViewImage(LayerViewImage &&other) :
	mImpl(move(other.mImpl))
{
}

LayerViewImage::LayerViewImage(const Fov &fov, boost::qvm::vec<size_t, 2> resolution, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
	mImpl(make_unique<Impl>(move(texture), fov, resolution))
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

const Geometry::Fov &LayerViewImage::GetFov() const
{
	return mImpl->Fov;
}

boost::qvm::vec<size_t, 2> LayerViewImage::GetResolution() const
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
