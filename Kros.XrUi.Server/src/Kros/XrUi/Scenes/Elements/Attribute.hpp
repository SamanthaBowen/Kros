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

#ifndef Kros_XrUi_Scenes_Elements_Attribute_hpp
#define Kros_XrUi_Scenes_Elements_Attribute_hpp

#include <variant>

namespace Kros::XrUi::Scenes
{
	enum class BuiltinAttribute :
		uint8_t
	{
		Null				= 0x00,
		// Spatial
		Position			= 0x01,
		Normal				= 0x02,
		Direction			= 0x03,
		X					= 0x04,
		Y					= 0x05,
		Z					= 0x06,
		W					= 0x07,
		// Color
		Color				= 0x08,
		Red					= 0x09,
		Green				= 0x0A,
		Blue				= 0x0B,
		Alpha				= 0x0C,
		// Misc Pixel
		Depth				= 0x0D,
		Stencil				= 0x0E,
		// Lighting
		RangeAndAttenuation	= 0x0F,
		Ambient				= 0x10,
		Diffuse				= 0x11,
		SpecularColor		= 0x12,
		SpecularShininess	= 0x13,
		Emissive			= 0x14,
		// Texturing
		TexturePoint		= 0x15,
		TextureUnit			= 0x16,
		Transform			= 0x17,
		// Topology
		VertexIndex			= 0x18,
		// Compatability
		PositionInViewSpace	= 0x20,
	};

	struct CustomAttributeDefinition
	{
		const char* Name;
	};

	class Attribute
	{
		public:
			inline static constexpr BuiltinAttribute Null					= BuiltinAttribute::Null;
			// Spatial
			inline static constexpr BuiltinAttribute Position				= BuiltinAttribute::Position;
			inline static constexpr BuiltinAttribute Normal					= BuiltinAttribute::Normal;
			inline static constexpr BuiltinAttribute Direction				= BuiltinAttribute::Direction;
			inline static constexpr BuiltinAttribute X						= BuiltinAttribute::X;
			inline static constexpr BuiltinAttribute Y						= BuiltinAttribute::Y;
			inline static constexpr BuiltinAttribute Z						= BuiltinAttribute::Z;
			inline static constexpr BuiltinAttribute W						= BuiltinAttribute::W;
			// Color and Misc Pixel
			inline static constexpr BuiltinAttribute Color					= BuiltinAttribute::Color;
			inline static constexpr BuiltinAttribute Red					= BuiltinAttribute::Red;
			inline static constexpr BuiltinAttribute Green					= BuiltinAttribute::Green;
			inline static constexpr BuiltinAttribute Blue					= BuiltinAttribute::Blue;
			inline static constexpr BuiltinAttribute Alpha					= BuiltinAttribute::Alpha;
			inline static constexpr BuiltinAttribute Depth					= BuiltinAttribute::Depth;
			inline static constexpr BuiltinAttribute Stencil				= BuiltinAttribute::Stencil;
			// Lighting
			inline static constexpr BuiltinAttribute RangeAndAttenuation	= BuiltinAttribute::RangeAndAttenuation;
			inline static constexpr BuiltinAttribute Ambient				= BuiltinAttribute::Ambient;
			inline static constexpr BuiltinAttribute Diffuse				= BuiltinAttribute::Diffuse;
			inline static constexpr BuiltinAttribute SpecularColor			= BuiltinAttribute::SpecularColor;
			inline static constexpr BuiltinAttribute SpecularShininess		= BuiltinAttribute::SpecularShininess;
			inline static constexpr BuiltinAttribute Emissive				= BuiltinAttribute::Emissive;
			// Texturing
			inline static constexpr BuiltinAttribute TexturePoint			= BuiltinAttribute::TexturePoint;
			inline static constexpr BuiltinAttribute TextureUnit			= BuiltinAttribute::TextureUnit;
			inline static constexpr BuiltinAttribute Transform				= BuiltinAttribute::Transform;
			// Topology
			inline static constexpr BuiltinAttribute VertexIndex			= BuiltinAttribute::VertexIndex;

			// Compatability
			inline static constexpr BuiltinAttribute PositionInViewSpace	= BuiltinAttribute::PositionInViewSpace;

			constexpr Attribute(BuiltinAttribute value);
			constexpr Attribute(const CustomAttributeDefinition* value);

			constexpr const BuiltinAttribute* TryGetBuiltin() const;

			constexpr bool operator ==(Attribute rhs) const;
			constexpr bool operator !=(Attribute rhs) const;

			constexpr size_t hash_code() const;
		private:
			std::variant<BuiltinAttribute, const CustomAttributeDefinition*> mValue;
	};

	inline constexpr Attribute::Attribute(BuiltinAttribute value) :
		mValue(value)
	{
	}

	inline constexpr Attribute::Attribute(const CustomAttributeDefinition* value) :
		mValue(value)
	{
	}

	inline constexpr bool Attribute::operator ==(Attribute rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool Attribute::operator !=(Attribute rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr const BuiltinAttribute* Attribute::TryGetBuiltin() const
	{
		return std::get_if<BuiltinAttribute>(&mValue);
	}

	inline constexpr size_t Attribute::hash_code() const
	{
		return std::hash<std::variant<BuiltinAttribute, const CustomAttributeDefinition*>>()(mValue);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::Attribute>
	{
		inline constexpr size_t operator ()(Kros::XrUi::Scenes::Attribute obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
