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

#ifndef Kros_XrUi_Scenes_Elements_Spatial_hpp
#define Kros_XrUi_Scenes_Elements_Spatial_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/size_of.hpp>

#include "../Attribute.hpp"
#include "../ElementFormat.hpp"
#include "../ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct StructTraits<boost::qvm::vec<T, 1>>
	{
		inline static const std::array<StructFormatField, 1> Fields
		{
			StructFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementTraits<T>::GetFormat() }
		};
	};

	template <typename T>
	struct StructTraits<boost::qvm::vec<T, 2>>
	{
		inline static const std::array<StructFormatField, 2> Fields
		{
			StructFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementTraits<T>::GetFormat() },
			StructFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementTraits<T>::GetFormat() }
		};
	};

	template <typename T>
	struct StructTraits<boost::qvm::vec<T, 3>>
	{
		inline static const std::array<StructFormatField, 3> Fields
		{
			StructFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementTraits<T>::GetFormat() },
			StructFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementTraits<T>::GetFormat() },
			StructFormatField { 2*Utils::size_of_in_bits<T>, Attribute::Z, ElementTraits<T>::GetFormat() }
		};
	};

	template <typename T>
	struct StructTraits<boost::qvm::vec<T, 4>>
	{
		inline static const std::array<StructFormatField, 4> Fields
		{
			StructFormatField { 0*Utils::size_of_in_bits<T>, Attribute::X, ElementTraits<T>::GetFormat() },
			StructFormatField { 1*Utils::size_of_in_bits<T>, Attribute::Y, ElementTraits<T>::GetFormat() },
			StructFormatField { 2*Utils::size_of_in_bits<T>, Attribute::Z, ElementTraits<T>::GetFormat() },
			StructFormatField { 3*Utils::size_of_in_bits<T>, Attribute::W, ElementTraits<T>::GetFormat() },
		};
	};
}

#endif
