#ifndef Unicorn_Xr_Styling_Groups_ButtonStyle_hpp
#define Unicorn_Xr_Styling_Groups_ButtonStyle_hpp

#include <optional>
#include <Unicorn/Utils/Hash/hash.hpp>

#include "../MaterialSpec.hpp"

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

	struct ButtonStyleSpec
	{
		MaterialSpec SlotMaterial;

		explicit operator ButtonStyle() const;

		/* TODO: 
		bool operator ==(const ButtonStyleSpec &rhs) const;
		bool operator !=(const ButtonStyleSpec &rhs) const;
		*/

		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		bool GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const;
		ButtonStyleSpec Cascade(const ButtonStyleSpec &upper) const;
		ButtonStyle Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const;
	};

	inline ButtonStyleSpec::operator ButtonStyle() const
	{
		return
			ButtonStyle
			{
				(const class Material &)(SlotMaterial)
			};
	}

	/* TODO: 
	inline bool ButtonStyleSpec::operator ==(const ButtonStyleSpec &rhs) const
	{
		return
			(SlotMaterial == rhs.SlotMaterial);
	}

	inline bool ButtonStyleSpec::operator !=(const ButtonStyleSpec &rhs) const
	{
		return
			(SlotMaterial != rhs.SlotMaterial);
	}
	*/

	inline bool ButtonStyleSpec::GetIsDefault() const
	{
		return
			(SlotMaterial == MaterialSpec::Unspecified);
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified() const
	{
		return
			SlotMaterial.GetIsFullySpecified();
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const
	{
		return
			SlotMaterial.GetIsFullySpecified(colors, model);
	}

	inline ButtonStyleSpec ButtonStyleSpec::Cascade(const ButtonStyleSpec &upper) const
	{
		return
			ButtonStyleSpec
			{
				SlotMaterial.Cascade(upper.SlotMaterial)
			};
	}

	inline ButtonStyle ButtonStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const
	{
		return
			ButtonStyle
			{
				SlotMaterial.Compute
				(
					colors,
					std::nullopt,
					parent ? (const class Material &)(parent->get().SlotMaterial) : std::optional<std::reference_wrapper<const class Material>>(std::nullopt)
				)
			};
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
