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

#include "ImageHandle.hpp"

#include <OgreTexture.h>
#include <OgreHardwarePixelBuffer.h>
#include <OgreGL3PlusTexture.h>

#include "detail/OgreInterop.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

ImageHandle::ImageHandle(shared_ptr<Ogre::Texture> ogre) :
	mOgre(move(ogre))
{
}

ImageHandle::ImageHandle(shared_ptr<void> impl) :
	mOgre(static_pointer_cast<Ogre::Texture>(move(impl)))
{
}

namespace
{
	shared_ptr<Ogre::Texture>&& CheckedForDynamicUsage(shared_ptr<Ogre::Texture>&& ogre)
	{
		if (ogre->getUsage() & Ogre::TextureUsage::TU_DYNAMIC)
			return move(ogre);
		else
			throw invalid_argument("Dyanmic Texture Handle can't hold a non-dynamic texture.");
	}
}

DynamicImageHandle::DynamicImageHandle(ImageHandle other) :
	ImageHandle(CheckedForDynamicUsage(move(other.mOgre)))
{
}

DynamicImageHandle::DynamicImageHandle(shared_ptr<void> impl) :
	ImageHandle(move(impl))
{
}

DynamicImageHandle::DynamicImageHandle(shared_ptr<Ogre::Texture> ogre) :
	ImageHandle(move(ogre))
{
}

ImageHandle::operator bool() const
{
	return bool(mOgre);
}

void ImageHandle::assign(std::nullptr_t rhs)
{
	mOgre = rhs;
}

size_t ImageHandle::hash_code() const
{
	return std::hash<const Ogre::Texture *>()(mOgre.get());
}

GraphicsApi ImageHandle::GetGraphicsApi() const
{
	if (dynamic_pointer_cast<Ogre::GL3PlusTexture>(mOgre))
		return GraphicsApi::Opengl;
	else
		throw logic_error("Internal Kros Error: Graphics API not supported.");
}

namespace
{
	ImageType ToKros(Ogre::TextureType ogre)
	{
		switch (ogre)
		{
			case Ogre::TextureType::TEX_TYPE_1D:
				return ImageType::_1d;
			case Ogre::TextureType::TEX_TYPE_2D:
				return ImageType::_2d;
			case Ogre::TextureType::TEX_TYPE_3D:
				return ImageType::_3d;
		}

		throw logic_error("Internal Kros Error: Not yet supported.");
	}
}

ImageFormat ImageHandle::GetFormat() const
{
	return
		{
			ToKros(mOgre->getFormat()),
			ImageShape
			{
				ToKros(mOgre->getTextureType()),
				vec<size_t, 3> { mOgre->getWidth(), mOgre->getHeight(), mOgre->getDepth() },
				mOgre->getNumFaces()
			},
			mOgre->getNumMipmaps() + 1
		};
}

shared_ptr<void> ImageHandle::GetImpl() const &
{
	return mOgre;
}

shared_ptr<void> ImageHandle::GetImpl() &&
{
	return std::move(mOgre);
}

shared_ptr<Ogre::Texture> ImageHandle::GetOgre() const &
{
	return mOgre;
}

shared_ptr<Ogre::Texture> ImageHandle::GetOgre() &&
{
	return std::move(mOgre);
}

void DynamicImageHandle::Set(const Image& value) const
{
	if (GetFormat() == value.GetFormat())
	{
		auto ogreBuffer = mOgre->getBuffer();
		ogreBuffer->lock(Ogre::HardwareBuffer::HBL_DISCARD);
		const auto &pixelBox = ogreBuffer->getCurrentLock();
		if (!pixelBox.isConsecutive())
			throw logic_error("Pixel box not consecutive.");
		
		const auto& valueBuffer = value.GetPixelBuffer();
		memcpy(pixelBox.data, valueBuffer.GetData(), valueBuffer.GetSize());

		ogreBuffer->unlock();
	}
	else
		throw invalid_argument("Formats don't match.");
}
