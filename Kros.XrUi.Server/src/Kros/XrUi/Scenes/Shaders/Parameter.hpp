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

#ifndef Kros_XrUi_Scenes_Shaders_Parameter_hpp
#define Kros_XrUi_Scenes_Shaders_Parameter_hpp

#include <variant>

namespace Kros::XrUi::Scenes
{
	enum class BuiltinParameter :
		uint8_t
	{
		// Function
		In					= 0x01,
		Out					= 0x02,
		// Vertex Function
		InVertex			= 0x03,
		OutVertex			= 0x04,
		// Fragment Function
		InFragment			= 0x05,
		OutFragment			= 0x06,
		// Spatial
		World				= 0x07,
		View				= 0x08,
		Projection			= 0x09,
		// Lighting
		Surface				= 0x0A,
		Light				= 0x0B,
		// Texturing
		TextureUnitViews	= 0x0C,
		// Rendering
		ViewportSize		= 0x0D,

		// Compatability
		Wvp					= 0x20,
		Wv					= 0x21,
		InverseTransposeWv	= 0x22, // inverse transpose of Wv
		NormalMatrix		= 0x23, // inverse transpose of Wv[0:3][0:3]
	};

	struct CustomParameterDefinition
	{
		const char* Name;
	};

	struct Attribute;
	struct ExpressionAccess;
	class Subparameter;

	class Parameter
	{
		public:
			// Function
			static const Parameter In;
			static const Parameter Out;
			// Vertex Function
			static const Parameter InVertex;
			static const Parameter OutVertex;
			// Fragment Function
			static const Parameter InFragment;
			static const Parameter OutFragment;
			// Spatial
			static const Parameter World;
			static const Parameter View;
			static const Parameter Projection;
			// Lighting
			static const Parameter Surface;
			static const Parameter Light;
			// Texturing
			static const Parameter TextureUnitViews;
			// Rendering
			static const Parameter ViewportSize;
			// Compatability
			static const Parameter Wvp;
			static const Parameter Wv;
			static const Parameter InverseTransposeWv;
			static const Parameter NormalMatrix;

			constexpr Parameter(BuiltinParameter value);
			constexpr Parameter(const CustomParameterDefinition* value);

			constexpr const BuiltinParameter* TryGetBuiltin() const;

			constexpr bool operator ==(Parameter rhs) const;
			constexpr bool operator !=(Parameter rhs) const;

			Subparameter operator /(Attribute rhs) const;
		private:
			std::variant<BuiltinParameter, const CustomParameterDefinition*> mValue;
	};

	inline constexpr Parameter::Parameter(BuiltinParameter value) :
		mValue(value)
	{
	}

	inline constexpr const Parameter Parameter::In					= BuiltinParameter::In;
	inline constexpr const Parameter Parameter::Out					= BuiltinParameter::Out;
	inline constexpr const Parameter Parameter::InVertex			= BuiltinParameter::InVertex;
	inline constexpr const Parameter Parameter::OutVertex			= BuiltinParameter::OutVertex;
	inline constexpr const Parameter Parameter::InFragment			= BuiltinParameter::InFragment;
	inline constexpr const Parameter Parameter::OutFragment			= BuiltinParameter::OutFragment;
	inline constexpr const Parameter Parameter::World				= BuiltinParameter::World;
	inline constexpr const Parameter Parameter::View				= BuiltinParameter::View;
	inline constexpr const Parameter Parameter::Projection			= BuiltinParameter::Projection;
	inline constexpr const Parameter Parameter::Surface				= BuiltinParameter::Surface;
	inline constexpr const Parameter Parameter::Light				= BuiltinParameter::Light;
	inline constexpr const Parameter Parameter::TextureUnitViews	= BuiltinParameter::TextureUnitViews;
	inline constexpr const Parameter Parameter::ViewportSize		= BuiltinParameter::ViewportSize;
	inline constexpr const Parameter Parameter::Wvp					= BuiltinParameter::Wvp;
	inline constexpr const Parameter Parameter::Wv					= BuiltinParameter::Wv;
	inline constexpr const Parameter Parameter::InverseTransposeWv	= BuiltinParameter::InverseTransposeWv;
	inline constexpr const Parameter Parameter::NormalMatrix		= BuiltinParameter::NormalMatrix;

	inline constexpr Parameter::Parameter(const CustomParameterDefinition* value) :
		mValue(value)
	{
	}

	inline constexpr bool Parameter::operator ==(Parameter rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool Parameter::operator !=(Parameter rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr const BuiltinParameter* Parameter::TryGetBuiltin() const
	{
		return std::get_if<BuiltinParameter>(&mValue);
	}
}

#include "Subparameter.hpp"

namespace Kros::XrUi::Scenes
{
	inline Subparameter Parameter::operator /(Attribute rhs) const
	{
		return Subparameter(*this) / rhs;
	}
}

#endif
