#include "LayerViewImage.hpp"

#include <boost/qvm/quat_operations.hpp>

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
	quat<double> Orientation;
	Fov Fov;
	vec<size_t, 2> Resolution;

	Impl(managed_unique_ptr<Ogre::GL3PlusTexture> texture, quat<double> orientation, const struct Fov &fov, vec<size_t, 2> resolution) :
		Texture(move(texture)),
		Orientation(orientation),
		Fov(fov),
		Resolution(resolution)
	{
	}
};

LayerViewImage::LayerViewImage(LayerViewImage &&other) :
	mImpl(move(other.mImpl))
{
}

LayerViewImage::LayerViewImage(quat<double> orientation, const Fov &fov, vec<size_t, 2> resolution, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
	mImpl(make_unique<Impl>(move(texture), orientation, fov, resolution))
{
}

LayerViewImage::LayerViewImage(const Fov &fov, vec<size_t, 2> resolution, managed_unique_ptr<Ogre::GL3PlusTexture> texture) :
	LayerViewImage(identity_quat<double>(), fov, resolution, move(texture))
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

quat<double> LayerViewImage::GetOrientation() const
{
	return mImpl->Orientation;
}

const Geometry::Fov &LayerViewImage::GetFov() const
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
