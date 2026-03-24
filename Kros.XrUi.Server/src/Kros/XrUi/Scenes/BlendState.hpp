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

#ifndef Kros_XrUi_Scenes_BlendState_hpp
#define Kros_XrUi_Scenes_BlendState_hpp

#include <Kros/Utils/Hash/hash.hpp>

namespace Kros::XrUi::Scenes
{
	enum class ColorBlendFactor :
		uint8_t
	{
		Zero,						// 0*x_i
		One,						// 1*x_i
		Source,						// src_i * x_i
		OneMinusSource,				// (1 - src_i) * x_i
		Destination,				// dst_i * x_i
		OneMinusDestination,		// (1 - dst_i) * x_i
		SourceAlpha,				// src_a * x_i
		OneMinusSourceAlpha,		// (1 - src_a) * x_i
		DestinationAlpha,			// dst_a * x_i
		OneMinusDestinationAlpha,	// (1 - dst_a) * x_i
	};

	enum class AlphaBlendFactor :
		uint8_t
	{
		Zero,					// 0*x_a
		One,					// 1*x_a
		Source,					// src_a * x_a
		OneMinusSource,			// (1 - src_a) * x_a
		Destination,			// dst_a * x_a
		OneMinusDestination,	// (1 - dst_a) * x_a
	};

	enum class BlendOperation :
		uint8_t
	{
		Add,				// src_i + dst_i
		Subtract,			// src_i - dst_i
		ReverseSubtract,	// dst_i - src_i
		Min,				// min(src_i, dst_i)
		Max,				// max(src_i, dst_i)
	};

	struct ColorBlendState
	{
		static const ColorBlendState Replace;
		static const ColorBlendState AlphaBlending;
		static const ColorBlendState AddWithPremultipliedAlpha;

		ColorBlendFactor SourceFactor;
		ColorBlendFactor DestinationFactor;
		BlendOperation Operation;

		constexpr bool operator ==(ColorBlendState rhs) const;
		constexpr size_t hash_code() const;
	};

	struct AlphaBlendState
	{
		static const AlphaBlendState Replace;
		static const AlphaBlendState AlphaBlending;
		static const AlphaBlendState Add;

		AlphaBlendFactor SourceFactor;
		AlphaBlendFactor DestinationFactor;
		BlendOperation Operation;

		constexpr bool operator ==(AlphaBlendState rhs) const;
		constexpr size_t hash_code() const;
	};

	struct BlendState
	{
		static const BlendState Replace;
		static const BlendState AlphaBlending;
		static const BlendState Add;

		ColorBlendState Color;
		AlphaBlendState Alpha;

		constexpr bool operator ==(BlendState rhs) const;
		constexpr bool operator !=(BlendState rhs) const;
		constexpr size_t hash_code() const;

		constexpr bool GetIsColorAndAlphaEquivalent() const;
	};

	inline constexpr const ColorBlendState ColorBlendState::Replace { ColorBlendFactor::One, ColorBlendFactor::Zero, BlendOperation::Add };
	inline constexpr const AlphaBlendState AlphaBlendState::Replace { AlphaBlendFactor::One, AlphaBlendFactor::Zero, BlendOperation::Add };

	inline constexpr const ColorBlendState ColorBlendState::AlphaBlending
	{
		ColorBlendFactor::SourceAlpha, ColorBlendFactor::OneMinusSourceAlpha, BlendOperation::Add
	};

	inline constexpr const AlphaBlendState AlphaBlendState::AlphaBlending
	{
		AlphaBlendFactor::One, AlphaBlendFactor::OneMinusSource, BlendOperation::Add
	};

	inline constexpr const ColorBlendState ColorBlendState::AddWithPremultipliedAlpha
	{
		ColorBlendFactor::One, ColorBlendFactor::One, BlendOperation::Add
	};

	inline constexpr const AlphaBlendState AlphaBlendState::Add
	{
		AlphaBlendFactor::One, AlphaBlendFactor::One, BlendOperation::Add
	};

	inline constexpr const BlendState BlendState::Replace { ColorBlendState::Replace, AlphaBlendState::Replace };
	inline constexpr const BlendState BlendState::AlphaBlending { ColorBlendState::AlphaBlending, AlphaBlendState::AlphaBlending };

	// TODO: This blending might be wrong.
	inline constexpr const BlendState BlendState::Add { ColorBlendState::AddWithPremultipliedAlpha, AlphaBlendState::Add };

	inline constexpr bool GetAreFactorsEquivalent(ColorBlendFactor color, AlphaBlendFactor alpha)
	{
		switch (color)
		{
			case ColorBlendFactor::Zero:
				return alpha == AlphaBlendFactor::Zero;
			case ColorBlendFactor::One:
				return alpha == AlphaBlendFactor::One;
			case ColorBlendFactor::Source:
			case ColorBlendFactor::SourceAlpha:
				return alpha == AlphaBlendFactor::Source;
			case ColorBlendFactor::OneMinusSource:
			case ColorBlendFactor::OneMinusSourceAlpha:
				return alpha == AlphaBlendFactor::OneMinusSource;
			case ColorBlendFactor::Destination:
			case ColorBlendFactor::DestinationAlpha:
				return alpha == AlphaBlendFactor::Destination;
			case ColorBlendFactor::OneMinusDestination:
			case ColorBlendFactor::OneMinusDestinationAlpha:
				return alpha == AlphaBlendFactor::OneMinusDestination;
		}
	}

	inline constexpr bool ColorBlendState::operator ==(ColorBlendState rhs) const
	{
		return
			(SourceFactor == rhs.SourceFactor) and
			(DestinationFactor == rhs.DestinationFactor) and
			(Operation == rhs.Operation);
	}

	inline constexpr bool AlphaBlendState::operator ==(AlphaBlendState rhs) const
	{
		return
			(SourceFactor == rhs.SourceFactor) and
			(DestinationFactor == rhs.DestinationFactor) and
			(Operation == rhs.Operation);
	}

	inline constexpr bool BlendState::operator ==(BlendState rhs) const
	{
		return
			(Color == rhs.Color) and
			(Alpha == rhs.Alpha);
	}

	inline constexpr bool BlendState::operator !=(BlendState rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr size_t ColorBlendState::hash_code() const
	{
		return Utils::combined_hash(SourceFactor, DestinationFactor, Operation);
	}

	inline constexpr size_t AlphaBlendState::hash_code() const
	{
		return Utils::combined_hash(SourceFactor, DestinationFactor, Operation);
	}

	inline constexpr size_t BlendState::hash_code() const
	{
		return Utils::combined_hash(Color, Alpha);
	}

	inline constexpr bool BlendState::GetIsColorAndAlphaEquivalent() const
	{
		if (Color.Operation == Alpha.Operation)
		{
			return
				GetAreFactorsEquivalent(Color.SourceFactor, Alpha.SourceFactor) and
				GetAreFactorsEquivalent(Color.DestinationFactor, Alpha.DestinationFactor);
		}
		else
			return false;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::BlendState>
	{
		inline constexpr size_t operator ()(const Kros::XrUi::Scenes::BlendState &obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
