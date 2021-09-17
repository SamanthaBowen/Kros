#ifndef Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp
#define Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp

#include <iostream>

#include <OgrePixelFormat.h>
#include "../../Elements/ElementFormat.hpp"
#include "../../Elements/ScalarEncoding.hpp"
#include "../../Elements/Pixel.hpp"

namespace Kros::XrUi::Scenes::detail
{
	template <typename T>
	inline ElementFormat MakeKrosElementFormat(std::initializer_list<Attribute> attributes)
	{
		ElementFormat result;

		size_t next = 0;

		for (const auto& attribute : attributes)
		{
			result.Fields.emplace_back(8 * next / sizeof(uint8_t), ScalarTraits<T>::Encoding, attribute);
			next += sizeof(T);
		}

		result.Size = next;
		return result;
	}

	template <typename T, typename... Attributes>
	inline ElementFormat MakeKrosElementFormat(Attributes... attributes)
	{
		return MakeKrosElementFormat<T>({ attributes... });
	}

	inline ElementFormat ToKros(Ogre::PixelFormat ogre)
	{
		switch (ogre)
		{
			case Ogre::PixelFormat::PF_UNKNOWN:
				throw std::invalid_argument("Unknown pixel format.");
			case Ogre::PixelFormat::PF_FLOAT32_RGB:
				return MakeKrosElementFormat<float>(Red, Green, Blue);
			case Ogre::PixelFormat::PF_FLOAT32_RGBA:
				return MakeKrosElementFormat<float>(Red, Green, Blue, Alpha);
			case Ogre::PixelFormat::PF_FLOAT32_R:
				return MakeKrosElementFormat<float>(Red);
			case Ogre::PixelFormat::PF_FLOAT32_GR:
				return MakeKrosElementFormat<float>(Green, Red);
		}

		throw std::logic_error("Not yet fully implemented.");
	}

	inline Ogre::PixelFormat ToOgre(ElementFormat kros)
	{
		if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_RGB))
			return Ogre::PixelFormat::PF_FLOAT32_RGB;
		else if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_RGBA))
			return Ogre::PixelFormat::PF_FLOAT32_RGBA;
		else if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_R))
			return Ogre::PixelFormat::PF_FLOAT32_R;
		else if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_GR))
			return Ogre::PixelFormat::PF_FLOAT32_GR;
		else
			throw std::logic_error("Not yet fully implemented.");
	}
}

#endif
