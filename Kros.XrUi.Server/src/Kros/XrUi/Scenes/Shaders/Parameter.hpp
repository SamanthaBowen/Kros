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
		Wvp					= 0x07,
		// Lighting
		Surface				= 0x08,
		Light				= 0x09,
		// Texturing
		TextureUnits		= 0x0A,
		TextureTransforms	= 0x0B,
		// Rendering
		ViewportSize		= 0x0C,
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
			static const Parameter Wvp;
			// Lighting
			static const Parameter Surface;
			static const Parameter Light;
			// Texturing
			static const Parameter TextureUnits;
			static const Parameter TextureTransforms;
			// Rendering
			static const Parameter ViewportSize;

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
	inline constexpr const Parameter Parameter::Wvp					= BuiltinParameter::Wvp;
	inline constexpr const Parameter Parameter::Surface				= BuiltinParameter::Surface;
	inline constexpr const Parameter Parameter::Light				= BuiltinParameter::Light;
	inline constexpr const Parameter Parameter::TextureUnits		= BuiltinParameter::TextureUnits;
	inline constexpr const Parameter Parameter::TextureTransforms	= BuiltinParameter::TextureTransforms;
	inline constexpr const Parameter Parameter::ViewportSize		= BuiltinParameter::ViewportSize;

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
