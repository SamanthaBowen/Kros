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

#ifndef Kros_XrUi_Styling_Groups_ButtonStyle_hpp
#define Kros_XrUi_Styling_Groups_ButtonStyle_hpp

#include <boost/qvm/vec.hpp>
#include <Kros/Utils/Geometry/BoostExtension/qvm_units.hpp>
#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "Kros/XrUi/Scenes/Materials/Material.hpp"
#include "Kros/XrUi/Scenes/Materials/PhongMaterial.hpp"

namespace Kros::XrUi::Styling
{
	class ColorStyle;

	struct ButtonStyle
	{
		/*!
			\brief The current distance that a button must be pressed to activate.

			If less than MaxTravel, this will not affect the size of the Widget.
		*/
		Geometry::Length Travel;

		/*!
			\brief The maximum distance that a button must be pressed to activate.

			This may affect the size of the Widget.
		*/
		Geometry::Length MaxTravel;

		Geometry::Length BlockDepth;						//!< The depth of the pushed block.
		Geometry::Length SlotDepth;							//!< The depth of the slot that holds a fully pushed-in block.
		boost::qvm::vec<Geometry::Length, 2> SlotPadding;	//!< The padding between the inside of the slot and the outside of the block.
		Utils::poly_any<Scenes::Material> SlotMaterial;

		ButtonStyle();

		ButtonStyle
		(
			Geometry::Length travel,
			Geometry::Length maxTravel,
			Geometry::Length blockDepth,
			Geometry::Length slotDepth,
			boost::qvm::vec<Geometry::Length, 2> slotPadding,
			Utils::poly_any<Scenes::Material> slotMaterial
		);

		bool operator ==(const ButtonStyle &rhs) const;
		bool operator !=(const ButtonStyle &rhs) const;

		size_t hash_code() const;
	};

	inline ButtonStyle::ButtonStyle() :
		Travel(0.0075*boost::units::si::meters),
		MaxTravel(0.0075*boost::units::si::meters),
		BlockDepth(0.01*boost::units::si::meters),
		SlotDepth(0.01*boost::units::si::meters),
		SlotPadding({ 0.00125*boost::units::si::meters, 0.00125*boost::units::si::meters }),
		SlotMaterial(Scenes::PhongMaterial({ 0.5, 0.5, 0.5, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }, { 0.25, 0.25, 0.25, 1.0 }))
	{
	}

	inline ButtonStyle::ButtonStyle
	(
		Geometry::Length travel,
		Geometry::Length maxTravel,
		Geometry::Length blockDepth,
		Geometry::Length slotDepth,
		boost::qvm::vec<Geometry::Length, 2> slotPadding,
		Utils::poly_any<Scenes::Material> slotMaterial
	) :
		Travel(travel),
		MaxTravel(maxTravel),
		BlockDepth(blockDepth),
		SlotDepth(slotDepth),
		SlotPadding(slotPadding),
		SlotMaterial(std::move(slotMaterial))
	{
	}

	inline bool ButtonStyle::operator ==(const ButtonStyle &rhs) const
	{
		return
			(Travel == rhs.Travel) and
			(MaxTravel == rhs.MaxTravel) and
			(BlockDepth == rhs.BlockDepth) and
			(SlotDepth == rhs.SlotDepth) and
			(X(SlotPadding) == X(rhs.SlotPadding)) and
			(Y(SlotPadding) == Y(rhs.SlotPadding)) and
			(SlotMaterial == rhs.SlotMaterial);
	}

	inline bool ButtonStyle::operator !=(const ButtonStyle &rhs) const
	{
		return
			(Travel != rhs.Travel) or
			(MaxTravel != rhs.MaxTravel) or
			(BlockDepth != rhs.BlockDepth) or
			(SlotDepth != rhs.SlotDepth) or
			(X(SlotPadding) != X(rhs.SlotPadding)) or
			(Y(SlotPadding) != Y(rhs.SlotPadding)) or
			(SlotMaterial != rhs.SlotMaterial);
	}

	inline size_t ButtonStyle::hash_code() const
	{
		return
			Utils::combined_hash
			(
				Travel.value(),
				MaxTravel.value(),
				BlockDepth.value(),
				SlotDepth.value(),
				X(SlotPadding).value(),
				Y(SlotPadding).value(),
				SlotMaterial
			);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::ButtonStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::ButtonStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
