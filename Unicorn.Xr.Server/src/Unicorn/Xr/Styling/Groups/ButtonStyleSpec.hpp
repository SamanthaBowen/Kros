#ifndef Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp
#define Unicorn_Xr_Styling_Groups_ButtonStyleSpec_hpp

#include <optional>

#include "ButtonStyle.hpp"
#include "ButtonLengthSpec.hpp"
#include "ButtonSlotPaddingSpec.hpp"
#include "ColorStyleSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Unicorn::Xr::Styling
{
	struct ButtonStyleSpec
	{
		ButtonLengthSpec BlockDepth;
		ButtonLengthSpec SlotDepth;
		ButtonSlotPaddingSpec SlotPadding;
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
				Geometry::Length(BlockDepth),
				Geometry::Length(SlotDepth),
				boost::qvm::vec<Geometry::Length, 2>(SlotPadding),
				(const class Material &)(SlotMaterial)
			};
	}

	/* TODO: 
	inline bool ButtonStyleSpec::operator ==(const ButtonStyleSpec &rhs) const
	{
		return
			(BlockDepth == rhs.BlockDepth) and
			(SlotDepth == rhs.SlotDepth) and
			(SlotPadding == rhs.SlotPadding) and
			(SlotMaterial == rhs.SlotMaterial);
	}

	inline bool ButtonStyleSpec::operator !=(const ButtonStyleSpec &rhs) const
	{
		return
			(BlockDepth != rhs.BlockDepth) or
			(SlotDepth != rhs.SlotDepth) or
			(SlotPadding != rhs.SlotPadding) or
			(SlotMaterial != rhs.SlotMaterial);
	}
	*/

	inline bool ButtonStyleSpec::GetIsDefault() const
	{
		return
			(BlockDepth == ButtonLengthSpec::Unspecified) and
			(SlotDepth == ButtonLengthSpec::Unspecified) and
			(SlotPadding == ButtonSlotPaddingSpec::Unspecified) and
			(SlotMaterial == MaterialSpec::Unspecified);
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified() const
	{
		return
			BlockDepth.GetIsFullySpecified() and
			SlotDepth.GetIsFullySpecified() and
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified();
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const
	{
		if (!SlotDepth.GetIsFullySpecified())
			return false;

		return
			BlockDepth.GetIsFullySpecified(Geometry::Length(SlotDepth)) and
			//SlotDepth.GetIsFullySpecified() and	// Already Checked
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified(colors, model);
	}

	inline ButtonStyleSpec ButtonStyleSpec::Cascade(const ButtonStyleSpec &upper) const
	{
		return
			ButtonStyleSpec
			{
				BlockDepth.Cascade(upper.BlockDepth),
				SlotDepth.Cascade(upper.SlotDepth),
				SlotPadding.Cascade(upper.SlotPadding),
				SlotMaterial.Cascade(upper.SlotMaterial)
			};
	}

	inline ButtonStyle ButtonStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const
	{
		const auto slotDepth = SlotDepth.Compute(parent ? Geometry::Length(parent->get().SlotDepth) : std::optional<Geometry::Length>(std::nullopt), std::nullopt);

		return
			ButtonStyle
			{
				BlockDepth.Compute(parent ? Geometry::Length(parent->get().BlockDepth) : std::optional<Geometry::Length>(std::nullopt), slotDepth),
				slotDepth,
				SlotPadding.Compute(parent ? boost::qvm::vec<Geometry::Length, 2>(parent->get().SlotPadding) : std::optional<boost::qvm::vec<Geometry::Length, 2>>(std::nullopt)),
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
