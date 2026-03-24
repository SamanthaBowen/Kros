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

#ifndef Kros_XrUi_Scenes_Prefabs_VertexWithNormal_hpp
#define Kros_XrUi_Scenes_Prefabs_VertexWithNormal_hpp

#include <boost/qvm/vec.hpp>

#include "../Elements/ElementTraits.hpp"

namespace Kros::XrUi::Scenes
{
	namespace Prefabs
	{
		struct VertexWithNormal
		{
			boost::qvm::vec<float, 3> Position;
			boost::qvm::vec<float, 3> Normal;
		};
	}

	template <>
	struct Scenes::StructTraits<Prefabs::VertexWithNormal>
	{
		inline static const std::array<StructFormatField, 2> Fields =
			{
				StructFormatField { Attribute::Position, &Prefabs::VertexWithNormal::Position },
				StructFormatField { Attribute::Normal, &Prefabs::VertexWithNormal::Normal }
			};
	};
}

#endif
