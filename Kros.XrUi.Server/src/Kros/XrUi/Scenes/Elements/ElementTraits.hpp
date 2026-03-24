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

#ifndef Kros_XrUi_Scenes_Elements_ElementTraits_hpp
#define Kros_XrUi_Scenes_Elements_ElementTraits_hpp

#include <type_traits>

#include "ScalarFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct ScalarTraits;

	template <typename T>
	struct StructTraits;

	namespace detail
	{
		template <typename T, typename Enable = void>
		struct HasScalarFormat : std::false_type {};

		template <typename T>
		struct HasScalarFormat<T, std::void_t<decltype(ScalarTraits<T>::Format)>> : std::true_type {};

		template <typename T, typename Enable = void>
		struct HasStructFields : std::false_type {};

		template <typename T>
		struct HasStructFields<T, std::void_t<decltype(StructTraits<T>::Fields)>> : std::true_type {};
	}

	template <typename T, typename Enable>
	struct ElementTraits;
}

#include "StructFormat.hpp"
#include "StructFormatField.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct ElementTraits<T, std::enable_if_t<detail::HasScalarFormat<T>::value and !detail::HasStructFields<T>::value>>
	{
		static inline constexpr ScalarFormat GetFormat()
		{
			return ScalarTraits<T>::Format;
		};

		static inline StructFormat GetVectorFormat(size_t dimensions)
		{
			const ScalarFormatInfo elementFormat = GetFormat();
			std::vector<StructFormatField> vectorFields;
			size_t offset = 0;
			BuiltinAttribute attr = BuiltinAttribute::X;

			for (size_t d = 0; d < dimensions; ++d)
			{
				vectorFields.emplace_back(offset, attr, elementFormat);
				offset += elementFormat.GetSizeInBits();

				if (attr == Attribute::X) attr = Attribute::Y;
				else if (attr == Attribute::Y) attr = Attribute::Z;
				else if (attr == Attribute::Z) attr = Attribute::W;
				else if (attr == Attribute::W) attr = Attribute::Null;
			}

			return StructFormat(std::move(vectorFields));
		}
	};

	template <typename T>
	struct ElementTraits<T, std::enable_if_t<detail::HasStructFields<T>::value and !detail::HasScalarFormat<T>::value>>
	{
		static inline StructFormat GetFormat()
		{
			static StructFormat sInstance =
				StructFormat
				{
					sizeof(T),
					StructTraits<T>::Fields
				};
			
			return sInstance;
		};

		static inline StructFormat GetVectorFormat(size_t dimensions)
		{
			const auto elementFormat = GetFormat();
			std::vector<StructFormatField> vectorFields;
			size_t offset = 0;
			BuiltinAttribute attr = BuiltinAttribute::X;

			for (size_t d = 0; d < dimensions; ++d)
			{
				vectorFields.emplace_back(offset, attr, elementFormat);
				offset += elementFormat.GetSizeInBits();

				if (attr == Attribute::X) attr = Attribute::Y;
				else if (attr == Attribute::Y) attr = Attribute::Z;
				else if (attr == Attribute::Z) attr = Attribute::W;
				else if (attr == Attribute::W) attr = Attribute::Null;
			}

			return StructFormat(std::move(vectorFields));
		}
	};

	template <> struct ScalarTraits<float> { static inline constexpr const ScalarFormat Format = ScalarFormat::Float32; };
	template <> struct ScalarTraits<double> { static inline constexpr const ScalarFormat Format = ScalarFormat::Float64; };
	template <> struct ScalarTraits<Utils::normalized_uint8> { static inline constexpr const ScalarFormat Format = ScalarFormat::NormalizedUInt8; };
	template <> struct ScalarTraits<uint16_t> { static inline constexpr const ScalarFormat Format = ScalarFormat::UInt16; };
	template <> struct ScalarTraits<uint32_t> { static inline constexpr const ScalarFormat Format = ScalarFormat::UInt32; };
}

#include "ElementTraitses/Pixel.hpp"
#include "ElementTraitses/Spatial.hpp"

#endif
