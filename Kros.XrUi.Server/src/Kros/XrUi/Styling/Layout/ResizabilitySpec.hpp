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

#ifndef Kros_XrUi_Styling_Layout_ResizabilitySpec_hpp
#define Kros_XrUi_Styling_Layout_ResizabilitySpec_hpp

#include "Resizability.hpp"
#include "LinearResizabilitySpec.hpp"
#include "Kros/XrUi/Styling/Groups/FlowStyleSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct PhysicalResizabilitySpec
	{
		LinearResizabilitySpec Horizontal;
		LinearResizabilitySpec Vertical;
		LinearResizabilitySpec Depthical;

		constexpr PhysicalResizabilitySpec();
		constexpr PhysicalResizabilitySpec(Resizability other);
		constexpr PhysicalResizabilitySpec(LinearResizabilitySpec horizontal, LinearResizabilitySpec vertical);
		constexpr PhysicalResizabilitySpec(LinearResizabilitySpec horizontal, LinearResizabilitySpec vertical, LinearResizabilitySpec depthical);

		constexpr explicit operator Resizability() const;

		constexpr bool operator ==(PhysicalResizabilitySpec rhs) const;
		constexpr bool operator !=(PhysicalResizabilitySpec rhs) const;

		constexpr bool GetIsFullySpecified() const;
		constexpr Resizability Compute(const Resizability *parent) const;
	};

	struct LogicalResizabilitySpec
	{
		LinearResizabilitySpec Primary;
		LinearResizabilitySpec Secondary;
		LinearResizabilitySpec Tertiary;

		constexpr LogicalResizabilitySpec(LinearResizabilitySpec primary, LinearResizabilitySpec secondary);
		constexpr LogicalResizabilitySpec(LinearResizabilitySpec primary, LinearResizabilitySpec secondary, LinearResizabilitySpec tertiary);

		constexpr bool operator ==(LogicalResizabilitySpec rhs) const;
		constexpr bool operator !=(LogicalResizabilitySpec rhs) const;

		constexpr bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
		constexpr Resizability Compute(const Resizability *parent, const Flow &flow) const;
	};

	struct ResizabilitySpec
	{
		public:
			static constexpr LinearResizabilitySpecOption Unspecified = LinearResizabilitySpecOption::Unspecified;
			static constexpr LinearResizabilitySpecOption Inherit = LinearResizabilitySpecOption::Inherit;

			constexpr ResizabilitySpec();
			constexpr ResizabilitySpec(Resizability other);
			constexpr ResizabilitySpec(LinearResizabilitySpecOption value);
			constexpr ResizabilitySpec(bool value);
			constexpr ResizabilitySpec(PhysicalResizabilitySpec value);
			constexpr ResizabilitySpec(LogicalResizabilitySpec value);

			constexpr explicit operator Resizability() const;

			constexpr bool operator ==(ResizabilitySpec rhs) const;
			constexpr bool operator !=(ResizabilitySpec rhs) const;

			constexpr bool GetIsDefault() const;
			constexpr bool GetIsFullySpecified(const FlowStyleSpec &flows) const;
			ResizabilitySpec GetCascaded(const ResizabilitySpec &upper) const;
			void Cascade(const ResizabilitySpec &upper);
			Resizability Compute(const Resizability *parent, const Flow &flow) const;
		private:
			std::variant
			<
				PhysicalResizabilitySpec,
				LogicalResizabilitySpec
			>
			mValue;
	};

	inline constexpr PhysicalResizabilitySpec::PhysicalResizabilitySpec() :
		PhysicalResizabilitySpec(LinearResizabilitySpec::Unspecified, LinearResizabilitySpec::Unspecified)
	{
	}

	inline constexpr PhysicalResizabilitySpec::PhysicalResizabilitySpec(Resizability other) :
		PhysicalResizabilitySpec(other.Horizontal, other.Vertical, other.Depthical)
	{
	}

	inline constexpr PhysicalResizabilitySpec::PhysicalResizabilitySpec(LinearResizabilitySpec horizontal, LinearResizabilitySpec vertical) :
		PhysicalResizabilitySpec(horizontal, vertical, LinearResizabilitySpec::Unspecified)
	{
	}

	inline constexpr PhysicalResizabilitySpec::PhysicalResizabilitySpec(LinearResizabilitySpec horizontal, LinearResizabilitySpec vertical, LinearResizabilitySpec depthical) :
		Horizontal(horizontal),
		Vertical(vertical),
		Depthical(depthical)
	{
	}

	inline constexpr PhysicalResizabilitySpec::operator Resizability() const
	{
		return Resizability(bool(Horizontal), bool(Vertical), bool(Depthical));
	}

	inline constexpr bool PhysicalResizabilitySpec::operator ==(PhysicalResizabilitySpec rhs) const
	{
		return
			(Horizontal == rhs.Horizontal) and
			(Vertical == rhs.Vertical) and
			(Depthical == rhs.Depthical);
	}

	inline constexpr bool PhysicalResizabilitySpec::operator !=(PhysicalResizabilitySpec rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr bool PhysicalResizabilitySpec::GetIsFullySpecified() const
	{
		return
			Horizontal.GetIsFullySpecified() and
			Vertical.GetIsFullySpecified() and
			Depthical.GetIsFullySpecified();
	}

	inline constexpr Resizability PhysicalResizabilitySpec::Compute(const Resizability *parent) const
	{
		return
			Resizability
			(
				Horizontal.Compute(parent ? &parent->Horizontal : nullptr),
				Vertical.Compute(parent ? &parent->Vertical : nullptr),
				Depthical.Compute(parent ? &parent->Depthical : nullptr)
			);
	}

	inline constexpr LogicalResizabilitySpec::LogicalResizabilitySpec(LinearResizabilitySpec primary, LinearResizabilitySpec secondary) :
		LogicalResizabilitySpec(primary, secondary, LinearResizabilitySpec::Unspecified)
	{
	}

	inline constexpr LogicalResizabilitySpec::LogicalResizabilitySpec
	(
		LinearResizabilitySpec primary, LinearResizabilitySpec secondary, LinearResizabilitySpec tertiary
	) :
		Primary(primary), Secondary(secondary), Tertiary(tertiary)
	{
	}

	inline constexpr bool LogicalResizabilitySpec::operator ==(LogicalResizabilitySpec rhs) const
	{
		return
			(Primary == rhs.Primary) and
			(Secondary == rhs.Secondary) and
			(Tertiary == rhs.Tertiary);
	}

	inline constexpr bool LogicalResizabilitySpec::operator !=(LogicalResizabilitySpec rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr bool LogicalResizabilitySpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		return
			flows.GetIsFullySpecified() and
			Primary.GetIsFullySpecified() and
			Secondary.GetIsFullySpecified() and
			Tertiary.GetIsFullySpecified();
	}

	inline constexpr Resizability LogicalResizabilitySpec::Compute(const Resizability *parent, const Flow &flow) const
	{
		switch (flow.Orientation)
		{
			case Orientation::Horizontal:
				return
					Resizability
					(
						Primary.Compute(parent ? &parent->Horizontal : nullptr),
						Secondary.Compute(parent ? &parent->Vertical : nullptr),
						Tertiary.Compute(parent ? &parent->Depthical : nullptr)
					);
			case Orientation::Vertical:
				return
					Resizability
					(
						Secondary.Compute(parent ? &parent->Horizontal : nullptr),
						Primary.Compute(parent ? &parent->Vertical : nullptr),
						Tertiary.Compute(parent ? &parent->Depthical : nullptr)
					);
		}

		throw std::invalid_argument("Invalid Orientation Enum Value");
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec() :
		ResizabilitySpec(Unspecified)
	{
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec(Resizability other) :
		ResizabilitySpec(PhysicalResizabilitySpec(other))
	{
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec(LinearResizabilitySpecOption value) :
		ResizabilitySpec(PhysicalResizabilitySpec(value, value, value))
	{
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec(bool value) :
		ResizabilitySpec(PhysicalResizabilitySpec(value, value, value))
	{
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec(PhysicalResizabilitySpec value) :
		mValue(value)
	{
	}

	inline constexpr ResizabilitySpec::ResizabilitySpec(LogicalResizabilitySpec value)
	{
		if (value.Primary == value.Secondary)
			mValue = PhysicalResizabilitySpec(value.Primary, value.Primary, value.Tertiary);
		else
			mValue = value;
	}

	inline constexpr ResizabilitySpec::operator Resizability() const
	{
		return Resizability(std::get<PhysicalResizabilitySpec>(mValue));
	}

	inline constexpr bool ResizabilitySpec::operator ==(ResizabilitySpec rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool ResizabilitySpec::operator !=(ResizabilitySpec rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool ResizabilitySpec::GetIsDefault() const
	{
		return *this == Unspecified;
	}

	inline constexpr bool ResizabilitySpec::GetIsFullySpecified(const FlowStyleSpec &flows) const
	{
		if (const auto *physical = std::get_if<PhysicalResizabilitySpec>(&mValue))
			return physical->GetIsFullySpecified();
		else if (const auto *logical = std::get_if<LogicalResizabilitySpec>(&mValue))
			return logical->GetIsFullySpecified(flows);
		else
			throw std::bad_variant_access();
	}
}

#endif
