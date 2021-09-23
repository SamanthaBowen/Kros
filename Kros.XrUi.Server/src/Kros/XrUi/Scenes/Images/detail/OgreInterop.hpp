#ifndef Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp
#define Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp

#include <iostream>

#include <OgrePixelFormat.h>
#include "../../Elements/ElementFormat.hpp"
#include "../../Elements/ScalarFormat.hpp"
#include "../../Elements/Pixel.hpp"

namespace Kros::XrUi::Scenes::detail
{
	template <typename T>
	inline ElementFormat MakeKrosPixelFormat(std::initializer_list<Attribute> attributes)
	{
		std::vector<ElementFormatField> fields;

		size_t next = 0;

		for (const auto& attribute : attributes)
		{
			fields.emplace_back(8 * next / sizeof(uint8_t), attribute, ElementFieldTraits<T>::Format);
			next += sizeof(T);
		}

		return ElementFormat(next, std::move(fields));
	}

	template <typename T, typename... Attributes>
	inline ElementFormat MakeKrosPixelFormat(Attributes... attributes)
	{
		return MakeKrosPixelFormat<T>({ attributes... });
	}

	inline ElementFormat ToKros(Ogre::PixelFormat ogre)
	{
		switch (ogre)
		{
			case Ogre::PixelFormat::PF_UNKNOWN:
				throw std::invalid_argument("Unknown pixel format.");
			case Ogre::PixelFormat::PF_FLOAT32_RGB:
				return MakeKrosPixelFormat<float>(Attribute::Red, Attribute::Green, Attribute::Blue);
			case Ogre::PixelFormat::PF_FLOAT32_RGBA:
				return MakeKrosPixelFormat<float>(Attribute::Red, Attribute::Green, Attribute::Blue, Attribute::Alpha);
			case Ogre::PixelFormat::PF_FLOAT32_R:
				return MakeKrosPixelFormat<float>(Attribute::Red);
			case Ogre::PixelFormat::PF_FLOAT32_GR:
				return MakeKrosPixelFormat<float>(Attribute::Green, Attribute::Red);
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
