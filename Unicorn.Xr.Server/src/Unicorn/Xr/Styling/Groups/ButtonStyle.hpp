#ifndef Unicorn_Xr_Styling_Groups_ButtonStyle_hpp
#define Unicorn_Xr_Styling_Groups_ButtonStyle_hpp

#include <Unicorn/Utils/Hash/hash.hpp>

#include "../Material.hpp"

namespace Unicorn::Xr::Styling
{
	class ColorStyle;

	struct ButtonStyle
	{
		Utils::poly_any<class Material> SlotMaterial;

		ButtonStyle();
		ButtonStyle(Utils::poly_any<class Material> slotMaterial);

		bool operator ==(const ButtonStyle &rhs) const;
		bool operator !=(const ButtonStyle &rhs) const;

		size_t hash_code() const;
	};

	inline ButtonStyle::ButtonStyle() :
		SlotMaterial(PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }))
	{
	}

	inline ButtonStyle::ButtonStyle
	(
		Utils::poly_any<class Material> slotMaterial
	) :
		SlotMaterial(std::move(slotMaterial))
	{
	}

	inline bool ButtonStyle::operator ==(const ButtonStyle &rhs) const
	{
		return
			SlotMaterial == rhs.SlotMaterial;
	}

	inline bool ButtonStyle::operator !=(const ButtonStyle &rhs) const
	{
		return
			SlotMaterial != rhs.SlotMaterial;
	}

	inline size_t ButtonStyle::hash_code() const
	{
		return Utils::combined_hash(SlotMaterial);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::ButtonStyle>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::ButtonStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
