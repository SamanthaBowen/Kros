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

#ifndef Kros_XrUi_Scenes_Meshes_Topologies_VertexIndex_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_VertexIndex_hpp

#include <array>

#include "../../Elements/StructFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T>
	struct VertexIndex
	{
		T Value;

		VertexIndex() = default;
		constexpr VertexIndex(T value);
	};

	using VertexIndex16 = VertexIndex<uint16_t>;
	using VertexIndex32 = VertexIndex<uint32_t>;

	template <typename T>
	inline constexpr VertexIndex<T>::VertexIndex(T value) :
		Value(value)
	{
	}

	template <typename T>
	struct StructTraits<VertexIndex<T>>
	{
		inline static const std::array<StructFormatField, 1> Fields =
			{
				StructFormatField { Attribute::VertexIndex, &VertexIndex<T>::Value }
			};
	};
}

#endif
