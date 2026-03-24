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

#ifndef Kros_XrUi_Scenes_Elements_ScalarFormat_hpp
#define Kros_XrUi_Scenes_Elements_ScalarFormat_hpp

#include <Kros/Utils/normalized_int.hpp>

namespace Kros::XrUi::Scenes
{
	enum class ScalarFormat
	{
		Void,
		// Floats
		Float32,
		Float64,
		// Normalized Integers
		NormalizedUInt8,
		// Unnormalized Integers
		UInt16,
		UInt32,
	};

	struct ScalarFormatInfo
	{
		ScalarFormat Value;

		constexpr ScalarFormatInfo(ScalarFormat value);
		constexpr operator ScalarFormat() const;

		constexpr size_t GetSize() const;
		constexpr size_t GetSizeInBits() const;
	};

	constexpr ScalarFormatInfo::ScalarFormatInfo(ScalarFormat value) :
		Value(value)
	{
	}

	constexpr ScalarFormatInfo::operator ScalarFormat() const
	{
		return Value;
	}

	constexpr size_t ScalarFormatInfo::GetSize() const
	{
		switch (Value)
		{
			case ScalarFormat::Void:
				return 0;
			case ScalarFormat::Float32:
				return sizeof(float);
			case ScalarFormat::Float64:
				return sizeof(double);
			case ScalarFormat::NormalizedUInt8:
				return sizeof(uint8_t);
			case ScalarFormat::UInt16:
				return sizeof(uint16_t);
			case ScalarFormat::UInt32:
				return sizeof(uint32_t);
		}
	}

	constexpr size_t ScalarFormatInfo::GetSizeInBits() const
	{
		return 8 * GetSize() / sizeof(uint8_t);
	}
}

#endif
