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

#ifndef Kros_XrUi_Scenes_CompositionState_hpp
#define Kros_XrUi_Scenes_CompositionState_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "BlendState.hpp"
#include "DepthState.hpp"

namespace Ogre
{
	class Pass;
}

namespace Kros::XrUi::Scenes
{
	enum class TransparancySorting
	{
		Off,
		Automatic
	};

	struct CompositionState
	{
		public:
			static const CompositionState Opaque;
			static const CompositionState Transparent;
			static const CompositionState Add;

			DepthState Depth;
			BlendState Blend;
			TransparancySorting TransparancySorting;

			CompositionState() = default;
			constexpr CompositionState(DepthState depth, BlendState blend, enum TransparancySorting transparancySorting);

			constexpr bool operator ==(CompositionState rhs) const;
			constexpr size_t hash_code() const;

			void WriteToOgre(Ogre::Pass* pass) const;
	};

	inline constexpr CompositionState::CompositionState(DepthState depth, BlendState blend, enum TransparancySorting transparancySorting) :
		Depth(depth),
		Blend(blend),
		TransparancySorting(transparancySorting)
	{
	}

	inline constexpr bool CompositionState::operator ==(CompositionState rhs) const
	{
		return
			(Depth == rhs.Depth) and
			(Blend == rhs.Blend) and
			(TransparancySorting == rhs.TransparancySorting);
	}

	inline constexpr size_t CompositionState::hash_code() const
	{
		return Utils::combined_hash(Depth, Blend, TransparancySorting);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::CompositionState>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Scenes::CompositionState &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
