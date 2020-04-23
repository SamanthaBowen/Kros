#ifndef Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp
#define Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp

#include <optional>

#include "ButtonStyle.hpp"
#include "ColorStyleSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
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

#endif
