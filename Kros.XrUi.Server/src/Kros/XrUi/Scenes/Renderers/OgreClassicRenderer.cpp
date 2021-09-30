#include "OgreClassicRenderer.hpp"

#include <OgreRoot.h>
#include <OgreImage.h>
#include <OgreRenderTexture.h>
#include <OgreTexture.h>
#include <OgreTextureManager.h>
#include <OgreHardwarePixelBuffer.h>

#include "../RenderTarget.hpp"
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

	shared_ptr<Ogre::RenderTarget> Manage(Ogre::RenderTarget* ogre)
	{
		return
			shared_ptr<Ogre::RenderTarget>
			(
				ogre,
				[](auto obj) { Ogre::Root::getSingleton().getRenderSystem()->destroyRenderTarget(obj->getName()); }
			);
	}
}

struct OgreClassicRenderer::Impl
{
	uint64_t TextureCount = 0;
	uint64_t SamplerCount = 0;
	uint64_t RenderTargetCount = 0;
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

namespace
{
	Ogre::TextureType ToOgre(ImageType kros)
	{
		switch (kros)
		{
			case ImageType::_1d:
				return Ogre::TextureType::TEX_TYPE_1D;
			case ImageType::_2d:
				return Ogre::TextureType::TEX_TYPE_2D;
			case ImageType::_3d:
				return Ogre::TextureType::TEX_TYPE_3D;
		}

		throw logic_error("Internal Kros Error: Not yet supported.");
	}
}

ImageHandle OgreClassicRenderer::MakeImage(Image image)
{
	const auto& format = image.GetFormat();
	const auto& shape = format.Shape;

	if (format.MipmapCount != 1)
		throw logic_error("Internal Kros Error: Images with mipmaps not yet supported.");

	Ogre::Image ogreImage
	(
		ToOgre(format.PixelFormat),
		shape.GetWidth(), shape.GetHeight(),
		shape.GetDepth(),
		(Ogre::uchar*)(image.GetPixelBuffer().GetData()),
		false
	);

	auto ogrePtr =
		Ogre::TextureManager::getSingleton().loadImage
		(
			"Tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			ogreImage,
			ToOgre(shape.Type),
			0 // TODO: from ImageFormat
			// TODO: gamma, preferredFormat, hwGammaCorrection
		);

	return ImageHandle(Manage(move(ogrePtr)));
}

DynamicImageHandle OgreClassicRenderer::MakeDynamicImage(ImageFormat format, bool writeOnly, bool isAttachable)
{
	const auto& shape = format.Shape;

	Ogre::TextureUsage textureUsage;

	textureUsage = writeOnly ? Ogre::TU_DYNAMIC_WRITE_ONLY : Ogre::TU_DYNAMIC;
	
	if (isAttachable)
		textureUsage = Ogre::TextureUsage(textureUsage | Ogre::TU_RENDERTARGET);

	auto ogrePtr =
		Ogre::TextureManager::getSingleton().createManual
		(
			"tex" + std::to_string(mImpl->TextureCount++),
			ResourceGroupName,
			ToOgre(shape.Type),
			shape.GetWidth(), shape.GetHeight(), shape.GetDepth(),
			0, // TODO: from ImageFormat
			ToOgre(format.PixelFormat),
			textureUsage
		);

	cout << "ogrePtr->getNumMipmaps() == " << ogrePtr->getNumMipmaps() << endl;

	return DynamicImageHandle(Manage(move(ogrePtr)));
}

RenderTargetHandle OgreClassicRenderer::MakeRenderTarget(RenderTarget renderTarget)
{
	auto& attachments = renderTarget.Attachments;

	auto ogrePtr =
		Ogre::Root::getSingleton().getRenderSystem()->createMultiRenderTarget
		(
			"ret" + std::to_string(mImpl->RenderTargetCount++)
		);

	ogrePtr->setAutoUpdated(false);

	for (size_t i = 0; i < attachments.size(); ++i)
		ogrePtr->bindSurface(i, move(attachments.at(i)).GetOgreTexture()->getBuffer()->getRenderTarget());

	return Manage(move(ogrePtr));
}

SamplerHandle OgreClassicRenderer::MakeSampler()
{
	auto ogrePtr =
		Ogre::TextureManager::getSingleton().createSampler
		(
			"sam" + std::to_string(mImpl->SamplerCount++)
		);

	return SamplerHandle(ogrePtr);
}
