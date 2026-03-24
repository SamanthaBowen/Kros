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

#ifndef Kros_XrUi_Scenes_DepthState_hpp
#define Kros_XrUi_Scenes_DepthState_hpp

#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::XrUi::Scenes
{
	enum class DepthTest :
		uint8_t
	{
		Less,
		LessOrEqual,
		Equal,
		GreaterOrEqual,
		Greater,
		NotEqual,
		Never,
		Always,
	};

	struct DepthState
	{
		DepthTest Test;
		bool Writes;

		constexpr DepthState();
		constexpr DepthState(DepthTest test, bool writes);

		constexpr bool operator ==(DepthState rhs) const;
		constexpr size_t hash_code() const;
	};

	inline constexpr DepthState::DepthState() :
		Test(DepthTest::LessOrEqual),
		Writes(true)
	{
	}

	inline constexpr DepthState::DepthState(DepthTest test, bool writes) :
		Test(test),
		Writes(writes)
	{
	}

	inline constexpr bool DepthState::operator ==(DepthState rhs) const
	{
		return
			(Test == rhs.Test) and
			(Writes == rhs.Writes);
	}

	inline constexpr size_t DepthState::hash_code() const
	{
		return Utils::combined_hash(Test, Writes);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::DepthState>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Scenes::DepthState &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
