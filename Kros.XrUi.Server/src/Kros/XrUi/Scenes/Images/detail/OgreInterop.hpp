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

#ifndef Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp
#define Kros_XrUi_Scenes_Images_detail_OgreInterop_hpp

#include <iostream>

#include <OgrePixelFormat.h>
#include "../../Elements/ElementFormat.hpp"

namespace Kros::XrUi::Scenes::detail
{
	inline StructFormat MakeKrosPixelFormat(ScalarFormatInfo fieldFormat, std::initializer_list<Attribute> attributes)
	{
		std::vector<StructFormatField> fields;

		size_t next = 0;

		for (const auto& attribute : attributes)
		{
			fields.emplace_back(8 * next / sizeof(uint8_t), attribute, fieldFormat);
			next += fieldFormat.GetSize();
		}

		return StructFormat(next, std::move(fields));
	}

	template <typename T>
	inline StructFormat MakeKrosPixelFormat(std::initializer_list<Attribute> attributes)
	{
		return MakeKrosPixelFormat(ElementTraits<T>::GetFormat(), attributes);
	}

	template <typename... Attributes>
	inline StructFormat MakeKrosPixelFormat(ScalarFormatInfo fieldFormat, Attributes... attributes)
	{
		return MakeKrosPixelFormat(fieldFormat, { attributes... });
	}

	template <typename T, typename... Attributes>
	inline StructFormat MakeKrosPixelFormat(Attributes... attributes)
	{
		return MakeKrosPixelFormat<T>({ attributes... });
	}

	inline StructFormat ToKros(Ogre::PixelFormat ogre)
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
			case Ogre::PixelFormat::PF_BYTE_RGB:
				return MakeKrosPixelFormat(ScalarFormat::NormalizedUInt8, Attribute::Red, Attribute::Green, Attribute::Blue);
			case Ogre::PixelFormat::PF_BYTE_RGBA:
				return MakeKrosPixelFormat(ScalarFormat::NormalizedUInt8, Attribute::Red, Attribute::Green, Attribute::Blue, Attribute::Alpha);
		}

		throw std::logic_error("Not yet fully implemented.");
	}

	inline Ogre::PixelFormat ToOgre(StructFormat kros)
	{
		if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_RGB))
			return Ogre::PixelFormat::PF_FLOAT32_RGB;
		else if
		(
			(kros ==  ElementTraits<Aux::Graphics::Colors::Rgba<float>>::GetFormat()) or
			(kros ==  ElementTraits<boost::qvm::vec<float, 4>>::GetFormat())
		)
			return Ogre::PixelFormat::PF_FLOAT32_RGBA;
		else if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_R))
			return Ogre::PixelFormat::PF_FLOAT32_R;
		else if (kros == ToKros(Ogre::PixelFormat::PF_FLOAT32_GR))
			return Ogre::PixelFormat::PF_FLOAT32_GR;
		else if (kros == ToKros(Ogre::PixelFormat::PF_BYTE_RGB))
			return Ogre::PixelFormat::PF_BYTE_RGB;
		else if (kros == ToKros(Ogre::PixelFormat::PF_BYTE_RGBA))
			return Ogre::PixelFormat::PF_BYTE_RGBA;
		else
			throw std::logic_error("Not yet fully implemented.");
	}
}

#endif
