#ifndef Kros_XrUi_Scenes_Elements_Attribute_hpp
#define Kros_XrUi_Scenes_Elements_Attribute_hpp

namespace Kros::XrUi::Scenes
{
	struct AttributeDefinition
	{
		const char* Name;
	};

	struct Attribute
	{
		const AttributeDefinition* Definition;

		constexpr bool operator ==(Attribute rhs) const;
		constexpr bool operator !=(Attribute rhs) const;
	};

	inline constexpr bool Attribute::operator ==(Attribute rhs) const
	{
		return Definition == rhs.Definition;
	}

	inline constexpr bool Attribute::operator !=(Attribute rhs) const
	{
		return Definition != rhs.Definition;
	}
}

#endif
