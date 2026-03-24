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

#ifndef Kros_XrUi_Styling_Groups_ButtonLengthSpec_hpp
#define Kros_XrUi_Styling_Groups_ButtonLengthSpec_hpp

#include "Kros/XrUi/Geometry/Quantities.hpp"

namespace Kros::XrUi::Styling
{
	enum class ButtonLengthOption
	{
		Unspecified,
	};

	enum class ButtonLengthReference
	{
		Inherit,
		MaxTravel,
		SlotDepth,
	};

	class ButtonLengthReferenceComputation
	{
		public:
			static constexpr ButtonLengthReference Inherit = ButtonLengthReference::Inherit;
			static constexpr ButtonLengthReference MaxTravel = ButtonLengthReference::MaxTravel;
			static constexpr ButtonLengthReference SlotDepth = ButtonLengthReference::SlotDepth;

			constexpr ButtonLengthReferenceComputation(ButtonLengthReference reference);
			constexpr explicit ButtonLengthReferenceComputation(ButtonLengthReference reference, double multiplier);

			constexpr bool operator ==(const ButtonLengthReferenceComputation &rhs) const;
			constexpr bool operator !=(const ButtonLengthReferenceComputation &rhs) const;

			constexpr ButtonLengthReferenceComputation operator *(double rhs) const;

			constexpr bool GetIsFullySpecified
			(
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;

			constexpr std::optional<Geometry::Length> TryCompute
			(
				std::optional<Geometry::Length> parent,
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;

			constexpr Geometry::Length Compute
			(
				std::optional<Geometry::Length> parent,
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;
		private:
			ButtonLengthReference mReference;
			double mMultiplier;
	};

	inline constexpr ButtonLengthReferenceComputation::ButtonLengthReferenceComputation(ButtonLengthReference reference) :
		mReference(reference),
		mMultiplier(1.0)
	{
	}

	inline constexpr ButtonLengthReferenceComputation::ButtonLengthReferenceComputation(ButtonLengthReference reference, double multiplier) :
		mReference(reference),
		mMultiplier(multiplier)
	{
	}

	inline constexpr bool ButtonLengthReferenceComputation::operator ==(const ButtonLengthReferenceComputation &rhs) const
	{
		return
			(mReference == rhs.mReference) and
			(mMultiplier == rhs.mMultiplier);
	}

	inline constexpr bool ButtonLengthReferenceComputation::operator !=(const ButtonLengthReferenceComputation &rhs) const
	{
		return
			(mReference != rhs.mReference) or
			(mMultiplier != rhs.mMultiplier);
	}

	inline constexpr ButtonLengthReferenceComputation ButtonLengthReferenceComputation::operator *(double rhs) const
	{
		return ButtonLengthReferenceComputation(mReference, mMultiplier * rhs);
	}

	inline constexpr bool ButtonLengthReferenceComputation::GetIsFullySpecified
	(
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		switch (mReference)
		{
			case Inherit:
				return false;
			case MaxTravel:
				return maxTravel.has_value();
			case SlotDepth:
				return slotDepth.has_value();
		}
	}

	inline constexpr std::optional<Geometry::Length> ButtonLengthReferenceComputation::TryCompute
	(
		std::optional<Geometry::Length> parent,
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		Geometry::Length length;

		switch (mReference)
		{
			case Inherit:
				if (parent.has_value())
					length = *parent;
				else
					return std::nullopt;
				break;
			case MaxTravel:
				if (maxTravel.has_value())
					length = *maxTravel;
				else
					return std::nullopt;
				break;
			case SlotDepth:
				if (slotDepth.has_value())
					length = *slotDepth;
				else
					return std::nullopt;
				break;
		}

		length *= mMultiplier;
		return length;
	}

	inline constexpr Geometry::Length ButtonLengthReferenceComputation::Compute
	(
		std::optional<Geometry::Length> parent,
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		return TryCompute(parent, maxTravel, slotDepth).value();
	}

	inline constexpr ButtonLengthReferenceComputation operator *(double multiplier, ButtonLengthReference reference)
	{
		return ButtonLengthReferenceComputation(reference, multiplier);
	}

	class ButtonLengthSpec
	{
		public:
			static constexpr ButtonLengthOption Unspecified = ButtonLengthOption::Unspecified;
			static constexpr ButtonLengthReference Inherit = ButtonLengthReference::Inherit;
			static constexpr ButtonLengthReference MaxTravel = ButtonLengthReference::MaxTravel;
			static constexpr ButtonLengthReference SlotDepth = ButtonLengthReference::SlotDepth;

			constexpr ButtonLengthSpec();
			constexpr ButtonLengthSpec(ButtonLengthOption value);
			constexpr ButtonLengthSpec(ButtonLengthReference value);
			constexpr ButtonLengthSpec(ButtonLengthReferenceComputation value);
			constexpr ButtonLengthSpec(Geometry::Length value);

			constexpr bool operator ==(ButtonLengthSpec rhs) const;
			constexpr bool operator !=(ButtonLengthSpec rhs) const;

			constexpr explicit operator Geometry::Length() const;

			constexpr bool GetIsDefault() const;
			constexpr bool GetIsFullySpecified() const;

			constexpr bool GetIsFullySpecified
			(
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;

			constexpr ButtonLengthSpec GetCascaded(const ButtonLengthSpec &upper) const;
			constexpr void Cascade(const ButtonLengthSpec &upper);

			constexpr std::optional<Geometry::Length> TryCompute
			(
				std::optional<Geometry::Length> parent,
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;

			constexpr Geometry::Length Compute
			(
				std::optional<Geometry::Length> parent,
				std::optional<Geometry::Length> maxTravel,
				std::optional<Geometry::Length> slotDepth
			) const;
		private:
			std::variant
			<
				ButtonLengthOption,
				ButtonLengthReferenceComputation,
				Geometry::Length
			> mValue;
	};

	inline constexpr ButtonLengthSpec::ButtonLengthSpec() :
		ButtonLengthSpec(Unspecified)
	{
	}

	inline constexpr ButtonLengthSpec::ButtonLengthSpec(ButtonLengthOption value) :
		mValue(value)
	{
	}

	inline constexpr ButtonLengthSpec::ButtonLengthSpec(ButtonLengthReference value) :
		mValue(value)
	{
	}

	inline constexpr ButtonLengthSpec::ButtonLengthSpec(ButtonLengthReferenceComputation value) :
		mValue(value)
	{
	}

	inline constexpr ButtonLengthSpec::ButtonLengthSpec(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr bool ButtonLengthSpec::operator ==(ButtonLengthSpec rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool ButtonLengthSpec::operator !=(ButtonLengthSpec rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr ButtonLengthSpec::operator Geometry::Length() const
	{
		return std::get<Geometry::Length>(mValue);
	}

	inline constexpr bool ButtonLengthSpec::GetIsDefault() const
	{
		return *this == Unspecified;
	}

	inline constexpr bool ButtonLengthSpec::GetIsFullySpecified() const
	{
		return GetIsFullySpecified(std::nullopt, std::nullopt);
	}
	
	inline constexpr bool ButtonLengthSpec::GetIsFullySpecified
	(
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		if (std::holds_alternative<ButtonLengthOption>(mValue))
			return false;
		else if (const auto referenceComputation = std::get_if<ButtonLengthReferenceComputation>(&mValue))
			return referenceComputation->GetIsFullySpecified(maxTravel, slotDepth);
		else if (std::holds_alternative<Geometry::Length>(mValue))
			return true;
		else
			throw std::bad_variant_access();
	}

	inline constexpr ButtonLengthSpec ButtonLengthSpec::GetCascaded(const ButtonLengthSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr void ButtonLengthSpec::Cascade(const ButtonLengthSpec &upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}

	inline constexpr std::optional<Geometry::Length> ButtonLengthSpec::TryCompute
	(
		std::optional<Geometry::Length> parent,
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		if (const auto option = std::get_if<ButtonLengthOption>(&mValue))
		{
			switch (*option)
			{
				case ButtonLengthOption::Unspecified:
					return parent;
			}
		}
		else if (const auto referenceComputation = std::get_if<ButtonLengthReferenceComputation>(&mValue))
			return referenceComputation->TryCompute(parent, maxTravel, slotDepth);
		else if (const auto length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else
			throw std::bad_variant_access();
	}

	inline constexpr Geometry::Length ButtonLengthSpec::Compute
	(
		std::optional<Geometry::Length> parent,
		std::optional<Geometry::Length> maxTravel,
		std::optional<Geometry::Length> slotDepth
	) const
	{
		return TryCompute(parent, maxTravel, slotDepth).value();
	}
}

#endif
