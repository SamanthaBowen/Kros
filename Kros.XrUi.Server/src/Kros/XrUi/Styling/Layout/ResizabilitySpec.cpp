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

#include "ResizabilitySpec.hpp"

#include <stdexcept>

using namespace std;
using namespace Kros::XrUi::Styling;

ResizabilitySpec ResizabilitySpec::GetCascaded(const ResizabilitySpec &upper) const
{
	if (const auto *physical = get_if<PhysicalResizabilitySpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalResizabilitySpec>(&upper.mValue))
		{
			return
				PhysicalResizabilitySpec
				(
					physical->Horizontal.GetCascaded(upperPhysical->Horizontal),
					physical->Vertical.GetCascaded(upperPhysical->Vertical),
					physical->Depthical.GetCascaded(upperPhysical->Depthical)
				);
		}
		else if (const auto *upperLogical = get_if<LogicalResizabilitySpec>(&upper.mValue))
		{
			if ((physical->Horizontal != Unspecified) and (physical->Vertical != Unspecified))
			{
				return
					PhysicalResizabilitySpec
					(
						physical->Horizontal, physical->Vertical,
						physical->Depthical.GetCascaded(upperLogical->Tertiary)
					);
			}
			else if ((physical->Horizontal == Unspecified) and (physical->Vertical == Unspecified))
			{
				return
					LogicalResizabilitySpec
					(
						upperLogical->Primary, upperLogical->Secondary,
						physical->Depthical.GetCascaded(upperLogical->Tertiary)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified logical resizability onto a partially specified physical resizability.");
		}
	}
	else if (const auto *logical = get_if<LogicalResizabilitySpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalResizabilitySpec>(&upper.mValue))
		{
			if ((logical->Primary != Unspecified) and (logical->Secondary != Unspecified))
			{
				return
					LogicalResizabilitySpec
					(
						logical->Primary, logical->Secondary,
						logical->Tertiary.GetCascaded(upperPhysical->Depthical)
					);
			}
			else if (upperPhysical->Horizontal == upperPhysical->Vertical)
			{
				// If horizontal and vertical of upper are equal, upper can be treated as a logical resizability spec.
				return
					LogicalResizabilitySpec
					(
						logical->Primary.GetCascaded(upperPhysical->Horizontal),
						logical->Secondary.GetCascaded(upperPhysical->Vertical),
						logical->Tertiary.GetCascaded(upperPhysical->Depthical)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified physical resizability onto a partially specified logical resizability.");
		}
		else if (const auto *upperLogical = get_if<LogicalResizabilitySpec>(&upper.mValue))
		{
			return
				LogicalResizabilitySpec
				(
					logical->Primary.GetCascaded(upperLogical->Primary),
					logical->Secondary.GetCascaded(upperLogical->Secondary),
					logical->Tertiary.GetCascaded(upperLogical->Tertiary)
				);
		}
	}

	throw bad_variant_access();
}

void ResizabilitySpec::Cascade(const ResizabilitySpec &upper)
{
	if (auto *physical = get_if<PhysicalResizabilitySpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalResizabilitySpec>(&upper.mValue))
		{
			physical->Horizontal.Cascade(upperPhysical->Horizontal);
			physical->Vertical.Cascade(upperPhysical->Vertical);
			physical->Depthical.Cascade(upperPhysical->Depthical);
			return;
		}
		else if (const auto *upperLogical = get_if<LogicalResizabilitySpec>(&upper.mValue))
		{
			if ((physical->Horizontal != Unspecified) and (physical->Vertical != Unspecified))
				physical->Depthical.Cascade(upperLogical->Tertiary);
			else if ((physical->Horizontal == Unspecified) and (physical->Vertical == Unspecified))
			{
				mValue =
					LogicalResizabilitySpec
					(
						upperLogical->Primary, upperLogical->Secondary,
						physical->Depthical.GetCascaded(upperLogical->Tertiary)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified logical resizability onto a partially specified physical resizability.");

			return;
		}
	}
	else if (auto *logical = get_if<LogicalResizabilitySpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalResizabilitySpec>(&upper.mValue))
		{
			if ((logical->Primary != Unspecified) and (logical->Secondary != Unspecified))
				logical->Tertiary.Cascade(upperPhysical->Depthical);
			else if (upperPhysical->Horizontal == upperPhysical->Vertical)
			{
				// If horizontal and vertical of upper are equal, upper can be treated as a logical resizability spec.
				logical->Primary.Cascade(upperPhysical->Horizontal);
				logical->Secondary.Cascade(upperPhysical->Vertical);
				logical->Tertiary.Cascade(upperPhysical->Depthical);
			}
			else
				throw invalid_argument("Can not cascade a specified physical resizability onto a partially specified logical resizability.");

			return;
		}
		else if (const auto *upperLogical = get_if<LogicalResizabilitySpec>(&upper.mValue))
		{
			logical->Primary.Cascade(upperLogical->Primary);
			logical->Secondary.Cascade(upperLogical->Secondary);
			logical->Tertiary.Cascade(upperLogical->Tertiary);
			return;
		}
	}

	throw bad_variant_access();
}

Resizability ResizabilitySpec::Compute(const Resizability *parent, const Flow &flow) const
{
	if (const auto *physical = get_if<PhysicalResizabilitySpec>(&mValue))
		return physical->Compute(parent);
	else if (const auto *logical = get_if<LogicalResizabilitySpec>(&mValue))
		return logical->Compute(parent, flow);
	else
		throw bad_variant_access();
}
