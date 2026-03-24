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

#ifndef Kros_XrUi_Scenes_ImageShape_hpp
#define Kros_XrUi_Scenes_ImageShape_hpp

#include <boost/qvm/vec_access.hpp>

#include "ImageType.hpp"

namespace Kros::XrUi::Scenes
{
	struct ImageShape
	{
		boost::qvm::vec<size_t, 3> Resolution;
		size_t ArraySize;
		ImageType Type;

		ImageShape(ImageType type, boost::qvm::vec<size_t, 3> resolution, size_t arraySize);

		bool operator ==(const ImageShape& rhs) const;
		bool operator !=(const ImageShape& rhs) const;

		size_t GetWidth() const;
		size_t GetHeight() const;
		size_t GetDepth() const;
		size_t GetArraySize() const;
		size_t GetPixelCount() const;
	};

	inline ImageShape::ImageShape(ImageType type, boost::qvm::vec<size_t, 3> resolution, size_t arraySize) :
		Resolution(resolution),
		ArraySize(arraySize),
		Type(type)
	{
		switch (Type)
		{
			case ImageType::_1d:
			case ImageType::_2d:
			case ImageType::_3d:
				if (ArraySize != 1)
					throw std::invalid_argument("Non-array images must have an array size of 1.");
				break;
		}
	}

	inline bool ImageShape::operator ==(const ImageShape& rhs) const
	{
		return
			(X(Resolution) == X(rhs.Resolution)) and
			(Y(Resolution) == Y(rhs.Resolution)) and
			(Z(Resolution) == Z(rhs.Resolution)) and
			(ArraySize == rhs.ArraySize) and
			(Type == rhs.Type);
	}

	inline bool ImageShape::operator !=(const ImageShape& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t ImageShape::GetWidth() const
	{
		return X(Resolution);
	}

	inline size_t ImageShape::GetHeight() const
	{
		return Y(Resolution);
	}

	inline size_t ImageShape::GetDepth() const
	{
		return Z(Resolution);
	}

	inline size_t ImageShape::GetArraySize() const
	{
		return ArraySize;
	}

	inline size_t ImageShape::GetPixelCount() const
	{
		return
			X(Resolution) * Y(Resolution) * Z(Resolution) * ArraySize;
	}
}

#endif
