#include "SolidColorLayer.hpp"

#include <OgreTextureManager.h>

#include "../detail/OgreMediaConvert.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Aux::Media::Video;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::Layers;

SolidColorLayer::SolidColorLayer(Colora color, PixelImageEncoding imageEncoding)
{
	mTexture =
		checked_dynamic_pointer_cast<Ogre::GL3PlusTexture>
		(
			Ogre::TextureManager::getSingleton().createManual
			(
				"Texture_" + to_string(uintptr_t(this)),
				Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
				Ogre::TextureType::TEX_TYPE_2D,
				1, 1,
				1, ToOgre(imageEncoding)
			)
		);

	Ogre::HardwarePixelBufferSharedPtr texBuf = mTexture->getBuffer();

	texBuf->lock(Ogre::HardwareBuffer::HBL_DISCARD);
	const auto &pixelBox = texBuf->getCurrentLock();
	Ogre::PixelUtil::packColour(Ogre::ColourValue(color.Red, color.Green, color.Blue, color.Alpha), mTexture->getFormat(), pixelBox.data);
	
	texBuf->unlock();
}

SolidColorLayer::~SolidColorLayer()
{
}

LayerFrame SolidColorLayer::Render(const Viewer *viewer)
{
	LayerFrame frame(viewer->GetSpace());

	for (const auto view : viewer->GetViews())
		frame.SetViewImage(view, Render(view));

	return frame;
}

LayerViewImage SolidColorLayer::Render(const View *view)
{
	return LayerViewImage(view->GetFov(), vec<size_t, 2> { 1, 1 }, mTexture);
}
