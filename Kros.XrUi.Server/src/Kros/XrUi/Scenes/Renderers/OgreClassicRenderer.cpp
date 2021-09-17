#include "OgreClassicRenderer.hpp"

#include <OgreImage.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>

#include "../Images/Image.hpp"
#include "../Images/detail/OgreInterop.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

namespace
{
	const auto ResourceGroupName = "Kros XR UI - Ogre Classic Renderer Managed";

	void RemoveTexture(Ogre::Texture* texture)
	{
		Ogre::TextureManager::getSingleton().remove(texture->getHandle());
	}

	shared_ptr<Ogre::Texture> Manage(shared_ptr<Ogre::Texture>&& ogre)
	{
		// Ogre resource managers add a shared pointer to an internal list, so this should be safe.
		return shared_ptr<Ogre::Texture>(ogre.get(), RemoveTexture);
	}
}

struct OgreClassicRenderer::Impl
{
	uint64_t TextureCount = 0;
};

OgreClassicRenderer::OgreClassicRenderer() :
	mImpl(make_unique<Impl>())
{
	Ogre::ResourceGroupManager::getSingleton().createResourceGroup(ResourceGroupName);
	Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(ResourceGroupName);
}

OgreClassicRenderer::~OgreClassicRenderer()
{
}

ImageHandle OgreClassicRenderer::MakeImage(Image image)
{
	const auto &format = image.GetFormat();

	Ogre::Image ogreImage
	(
		ToOgre(format.PixelFormat),
		image.GetWidth(), image.GetHeight(),
		1, // TODO: image.GetDepth()
		(Ogre::uchar*)(image.GetPixelBuffer().GetData()),
		false
	);

	auto ogrePtr =
		Ogre::TextureManager::getSingleton().loadImage
		(
			"Tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			ogreImage,
			Ogre::TEX_TYPE_2D, // TODO: From ImageFormat
			0 // TODO: Ogre::MIP_DEFAULT or from ImageFormat?
			// TODO: gamma, preferredFormat, hwGammaCorrection
		);

	return ImageHandle(Manage(move(ogrePtr)));
}

DynamicImageHandle OgreClassicRenderer::MakeDynamicImage(ImageFormat format, bool writeOnly)
{
	auto ogrePtr =
		Ogre::TextureManager::getSingleton().createManual
		(
			"Tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			Ogre::TEX_TYPE_2D, // TODO: From ImageFormat
			format.GetWidth(), format.GetHeight(),
			0, // TODO: Ogre::MIP_DEFAULT or from ImageFormat?
			ToOgre(format.PixelFormat),
			writeOnly ? Ogre::TU_DYNAMIC_WRITE_ONLY : Ogre::TU_DYNAMIC // TODO: Maybe these aren't the best settings for non-writeOnly.
		);

	return DynamicImageHandle(Manage(move(ogrePtr)));
}

SamplerHandle OgreClassicRenderer::MakeSampler()
{
	return SamplerHandle(make_shared<Ogre::Sampler>());
}
