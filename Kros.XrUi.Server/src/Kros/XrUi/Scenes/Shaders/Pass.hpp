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

#ifndef Kros_XrUi_Scenes_Shaders_Pass_hpp
#define Kros_XrUi_Scenes_Shaders_Pass_hpp

#include "Kros/XrUi/Scenes/CompositionState.hpp"
#include "Kros/XrUi/Scenes/PrimitiveFaces.hpp"
#include "GraphicsProgramHandle.hpp"

namespace Kros::XrUi::Scenes
{
	struct Pass
	{
		GraphicsProgramHandle GraphicsProgram;
		PrimitiveFaces PrimitiveFaces;
		CompositionState CompositionState;

		Pass();
		Pass(GraphicsProgramHandle graphicsProgram, enum PrimitiveFaces primitiveFaces, struct CompositionState compositionState);
		Pass(GraphicsProgramHandle graphicsProgram, struct CompositionState compositionState);

		bool operator ==(const Pass& rhs) const;
		bool operator !=(const Pass& rhs) const;

		size_t hash_code() const;
	};

	inline Pass::Pass(GraphicsProgramHandle graphicsProgram, enum PrimitiveFaces primitiveFaces, struct CompositionState compositionState) :
		GraphicsProgram(std::move(graphicsProgram)),
		PrimitiveFaces(primitiveFaces),
		CompositionState(compositionState)
	{
	}

	inline Pass::Pass(GraphicsProgramHandle graphicsProgram, struct CompositionState compositionState) :
		Pass(std::move(graphicsProgram), PrimitiveFaces::Front, compositionState)
	{
	}

	inline bool Pass::operator ==(const Pass& rhs) const
	{
		return
			(GraphicsProgram == rhs.GraphicsProgram) and
			(PrimitiveFaces == rhs.PrimitiveFaces) and
			(CompositionState == rhs.CompositionState);
	}

	inline bool Pass::operator !=(const Pass& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t Pass::hash_code() const
	{
		return Utils::combined_hash(GraphicsProgram, PrimitiveFaces, CompositionState);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Pass>
	{
		size_t operator ()(const Kros::XrUi::Scenes::Pass &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
