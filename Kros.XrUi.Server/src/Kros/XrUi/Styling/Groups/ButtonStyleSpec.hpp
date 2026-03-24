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

#ifndef Kros_XrUi_Styling_Groups_ButtonStyleSpec_hpp
#define Kros_XrUi_Styling_Groups_ButtonStyleSpec_hpp

#include <optional>

#include "ButtonStyle.hpp"
#include "ButtonLengthSpec.hpp"
#include "ButtonSlotPaddingSpec.hpp"
#include "ColorStyleSpec.hpp"
#include "../MaterialSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct ButtonStyleSpec
	{
		static const ButtonStyleSpec Unspecified;
		static const ButtonStyleSpec Inherit;

		ButtonLengthSpec Travel;
		ButtonLengthSpec MaxTravel;
		ButtonLengthSpec BlockDepth;
		ButtonLengthSpec SlotDepth;
		ButtonSlotPaddingSpec SlotPadding;
		MaterialSpec SlotMaterial;

		constexpr ButtonStyleSpec() = default;
		ButtonStyleSpec(const ButtonStyle &other);

		ButtonStyleSpec
		(
			ButtonLengthSpec travel,
			ButtonLengthSpec maxTravel,
			ButtonLengthSpec blockDepth,
			ButtonLengthSpec slotDepth,
			ButtonSlotPaddingSpec slotPadding,
			MaterialSpec slotMaterial
		);

		explicit operator ButtonStyle() const;

		/* TODO: 
		bool operator ==(const ButtonStyleSpec &rhs) const;
		bool operator !=(const ButtonStyleSpec &rhs) const;
		*/

		bool GetIsDefault() const;
		bool GetIsFullySpecified() const;
		bool GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const;
		ButtonStyleSpec GetCascaded(const ButtonStyleSpec &upper) const;
		void Cascade(const ButtonStyleSpec &upper);
		ButtonStyle Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const;
	};

	inline ButtonStyleSpec::ButtonStyleSpec(const ButtonStyle &other) :
		Travel(other.Travel),
		MaxTravel(other.MaxTravel),
		BlockDepth(other.BlockDepth),
		SlotDepth(other.SlotDepth),
		SlotPadding(other.SlotPadding),
		SlotMaterial(other.SlotMaterial)
	{
	}

	inline ButtonStyleSpec::ButtonStyleSpec
	(
		ButtonLengthSpec travel,
		ButtonLengthSpec maxTravel,
		ButtonLengthSpec blockDepth,
		ButtonLengthSpec slotDepth,
		ButtonSlotPaddingSpec slotPadding,
		MaterialSpec slotMaterial
	) :
		Travel(travel),
		MaxTravel(maxTravel),
		BlockDepth(blockDepth),
		SlotDepth(slotDepth),
		SlotPadding(slotPadding),
		SlotMaterial(slotMaterial)
	{
	}

	inline ButtonStyleSpec::operator ButtonStyle() const
	{
		return
			ButtonStyle
			{
				Geometry::Length(Travel),
				Geometry::Length(MaxTravel),
				Geometry::Length(BlockDepth),
				Geometry::Length(SlotDepth),
				boost::qvm::vec<Geometry::Length, 2>(SlotPadding),
				(const Scenes::Material &)(SlotMaterial)
			};
	}

	/* TODO: 
	inline bool ButtonStyleSpec::operator ==(const ButtonStyleSpec &rhs) const
	{
		return
			(Travel == rhs.Travel) and
			(MaxTravel == rhs.MaxTravel) and
			(BlockDepth == rhs.BlockDepth) and
			(SlotDepth == rhs.SlotDepth) and
			(SlotPadding == rhs.SlotPadding) and
			(SlotMaterial == rhs.SlotMaterial);
	}

	inline bool ButtonStyleSpec::operator !=(const ButtonStyleSpec &rhs) const
	{
		return
			(Travel != rhs.Travel) or
			(MaxTravel != rhs.MaxTravel) or
			(BlockDepth != rhs.BlockDepth) or
			(SlotDepth != rhs.SlotDepth) or
			(SlotPadding != rhs.SlotPadding) or
			(SlotMaterial != rhs.SlotMaterial);
	}
	*/

	inline bool ButtonStyleSpec::GetIsDefault() const
	{
		return
			(Travel == ButtonLengthSpec::Unspecified) and
			(MaxTravel == ButtonLengthSpec::Unspecified) and
			(BlockDepth == ButtonLengthSpec::Unspecified) and
			(SlotDepth == ButtonLengthSpec::Unspecified) and
			(SlotPadding == ButtonSlotPaddingSpec::Unspecified) and
			(SlotMaterial == MaterialSpec::Unspecified);
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified() const
	{
		return
			Travel.GetIsFullySpecified() and
			MaxTravel.GetIsFullySpecified() and
			BlockDepth.GetIsFullySpecified() and
			SlotDepth.GetIsFullySpecified() and
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified();
	}

	inline bool ButtonStyleSpec::GetIsFullySpecified(const ColorStyleSpec &colors, const ModelStyleSpec &model) const
	{
		// Precompute
		auto maxTravel = MaxTravel.TryCompute(std::nullopt, std::nullopt, std::nullopt);
		auto slotDepth = SlotDepth.TryCompute(std::nullopt, std::nullopt, std::nullopt);

		maxTravel = MaxTravel.TryCompute(std::nullopt, std::nullopt, slotDepth);
		slotDepth = SlotDepth.TryCompute(std::nullopt, maxTravel, std::nullopt);

		return
			Travel.GetIsFullySpecified(maxTravel, slotDepth) and
			maxTravel.has_value() and
			BlockDepth.GetIsFullySpecified(maxTravel, slotDepth) and
			slotDepth.has_value() and
			SlotPadding.GetIsFullySpecified() and
			SlotMaterial.GetIsFullySpecified(colors, model);
	}

	inline ButtonStyleSpec ButtonStyleSpec::GetCascaded(const ButtonStyleSpec &upper) const
	{
		return
			ButtonStyleSpec
			{
				Travel.GetCascaded(upper.Travel),
				MaxTravel.GetCascaded(upper.MaxTravel),
				BlockDepth.GetCascaded(upper.BlockDepth),
				SlotDepth.GetCascaded(upper.SlotDepth),
				SlotPadding.GetCascaded(upper.SlotPadding),
				SlotMaterial.GetCascaded(upper.SlotMaterial)
			};
	}

	inline void ButtonStyleSpec::Cascade(const ButtonStyleSpec &upper)
	{
		Travel.Cascade(upper.Travel);
		MaxTravel.Cascade(upper.MaxTravel);
		BlockDepth.Cascade(upper.BlockDepth);
		SlotDepth.Cascade(upper.SlotDepth);
		SlotPadding.Cascade(upper.SlotPadding);
		SlotMaterial.Cascade(upper.SlotMaterial);
	}

	inline ButtonStyle ButtonStyleSpec::Compute(const ColorStyle &colors, std::optional<std::reference_wrapper<const ButtonStyle>> parent) const
	{
		const auto parentMaxTravel = parent ? Geometry::Length(parent->get().MaxTravel) : std::optional<Geometry::Length>(std::nullopt);
		const auto parentSlotDepth = parent ? Geometry::Length(parent->get().SlotDepth) : std::optional<Geometry::Length>(std::nullopt);

		// Precompute.
		auto maxTravel = MaxTravel.TryCompute(parentMaxTravel, std::nullopt, std::nullopt);
		auto slotDepth = SlotDepth.TryCompute(parentSlotDepth, std::nullopt, std::nullopt);

		// Compute.
		maxTravel = MaxTravel.Compute(parentMaxTravel, std::nullopt, slotDepth);
		slotDepth = SlotDepth.Compute(parentSlotDepth, maxTravel, std::nullopt);

		return
			ButtonStyle
			{
				Travel.Compute(parent ? Geometry::Length(parent->get().Travel) : std::optional<Geometry::Length>(std::nullopt), maxTravel, slotDepth),
				*maxTravel,
				BlockDepth.Compute(parent ? Geometry::Length(parent->get().BlockDepth) : std::optional<Geometry::Length>(std::nullopt), maxTravel, slotDepth),
				*slotDepth,
				SlotPadding.Compute(parent ? boost::qvm::vec<Geometry::Length, 2>(parent->get().SlotPadding) : std::optional<boost::qvm::vec<Geometry::Length, 2>>(std::nullopt)),
				SlotMaterial.Compute
				(
					colors,
					std::nullopt,
					parent
						? (const Scenes::Material &)(parent->get().SlotMaterial)
						: std::optional<std::reference_wrapper<const Scenes::Material>>(std::nullopt)
				)
			};
	}
}

#endif
