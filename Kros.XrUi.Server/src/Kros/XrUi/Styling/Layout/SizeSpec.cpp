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

#include "SizeSpec.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

const SizeSpec SizeSpec::Inherit	= SizeSpec(SizeLengthSpec::Inherit);
const SizeSpec SizeSpec::Auto		= SizeSpec(SizeLengthSpec::Auto);
const SizeSpec SizeSpec::Zero		= SizeSpec(SizeLengthSpec::Zero);
const SizeSpec SizeSpec::Infinity	= SizeSpec(SizeLengthSpec::Infinity);

SizeLengthComputed SizeLengthSpec::Compute(const SizeLengthComputed *parent) const
{
	if (const auto *option = get_if<SizeLengthSpecOption>(&mValue))
	{
		switch (*option)
		{
			case Unspecified:
			case Auto:
				return SizeLengthComputed::Auto;
			case Inherit:
				return parent ? *parent : SizeLengthComputed::Auto;
		}
	}
	else if (const auto *length = get_if<Length>(&mValue))
		return *length;
	else if (const auto *ratio = get_if<SizeLengthContainerRatio>(&mValue))
		return *ratio;
	else
		throw bad_variant_access();
}

SizeSpec SizeSpec::GetCascaded(const SizeSpec &upper) const
{
	if (const auto *physical = get_if<PhysicalSizeSpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalSizeSpec>(&upper.mValue))
		{
			return
				PhysicalSizeSpec
				(
					physical->X.GetCascaded(upperPhysical->X),
					physical->Y.GetCascaded(upperPhysical->Y),
					physical->Z.GetCascaded(upperPhysical->Z)
				);
		}
		else if (const auto *upperLogical = get_if<LogicalSizeSpec>(&upper.mValue))
		{
			if ((physical->X != Unspecified) and (physical->Y != Unspecified))
			{
				return
					PhysicalSizeSpec
					(
						physical->X, physical->Y,
						physical->Z.GetCascaded(upperLogical->Tertiary)
					);
			}
			else if ((physical->X == Unspecified) and (physical->Y == Unspecified))
			{
				return
					LogicalSizeSpec
					(
						upperLogical->Primary, upperLogical->Secondary,
						physical->Z.GetCascaded(upperLogical->Tertiary)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified logical size onto a partially specified physical size.");
		}
	}
	else if (const auto *logical = get_if<LogicalSizeSpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalSizeSpec>(&upper.mValue))
		{
			if ((logical->Primary != Unspecified) and (logical->Secondary != Unspecified))
			{
				return
					LogicalSizeSpec
					(
						logical->Primary, logical->Secondary,
						logical->Tertiary.GetCascaded(upperPhysical->Z)
					);
			}
			else if (upperPhysical->X == upperPhysical->Y)
			{
				// If X and Y of upper are equal, upper can be treated as a logical size spec.
				return
					LogicalSizeSpec
					(
						logical->Primary.GetCascaded(upperPhysical->X),
						logical->Secondary.GetCascaded(upperPhysical->Y),
						logical->Tertiary.GetCascaded(upperPhysical->Z)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified physical size onto a partially specified logical size.");
		}
		else if (const auto *upperLogical = get_if<LogicalSizeSpec>(&upper.mValue))
		{
			return
				LogicalSizeSpec
				(
					logical->Primary.GetCascaded(upperLogical->Primary),
					logical->Secondary.GetCascaded(upperLogical->Secondary),
					logical->Tertiary.GetCascaded(upperLogical->Tertiary)
				);
		}
	}

	throw bad_variant_access();
}

void SizeSpec::Cascade(const SizeSpec &upper)
{
	if (auto *physical = get_if<PhysicalSizeSpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalSizeSpec>(&upper.mValue))
		{
			physical->X.Cascade(upperPhysical->X);
			physical->Y.Cascade(upperPhysical->Y);
			physical->Z.Cascade(upperPhysical->Z);
			return;
		}
		else if (const auto *upperLogical = get_if<LogicalSizeSpec>(&upper.mValue))
		{
			if ((physical->X != Unspecified) and (physical->Y != Unspecified))
				physical->Z.Cascade(upperLogical->Tertiary);
			else if ((physical->X == Unspecified) and (physical->Y == Unspecified))
			{
				mValue =
					LogicalSizeSpec
					(
						upperLogical->Primary, upperLogical->Secondary,
						physical->Z.GetCascaded(upperLogical->Tertiary)
					);
			}
			else
				throw invalid_argument("Can not cascade a specified logical size onto a partially specified physical size.");

			return;
		}
	}
	else if (auto *logical = get_if<LogicalSizeSpec>(&mValue))
	{
		if (const auto *upperPhysical = get_if<PhysicalSizeSpec>(&upper.mValue))
		{
			if ((logical->Primary != Unspecified) and (logical->Secondary != Unspecified))
				logical->Tertiary.Cascade(upperPhysical->Z);
			else if (upperPhysical->X == upperPhysical->Y)
			{
				// If X and Y of upper are equal, upper can be treated as a logical size spec.
				logical->Primary.Cascade(upperPhysical->X);
				logical->Secondary.Cascade(upperPhysical->Y);
				logical->Tertiary.Cascade(upperPhysical->Z);
			}
			else
				throw invalid_argument("Can not cascade a specified physical size onto a partially specified logical size.");

			return;
		}
		else if (const auto *upperLogical = get_if<LogicalSizeSpec>(&upper.mValue))
		{
			logical->Primary.Cascade(upperLogical->Primary);
			logical->Secondary.Cascade(upperLogical->Secondary);
			logical->Tertiary.Cascade(upperLogical->Tertiary);
			return;
		}
	}

	throw bad_variant_access();
}

SizeComputed PhysicalSizeSpec::Compute(const SizeComputed *parent) const
{
	return
		SizeComputed
		(
			X.Compute(parent ? &(parent->X) : nullptr),
			Y.Compute(parent ? &(parent->Y) : nullptr),
			Z.Compute(parent ? &(parent->Z) : nullptr)
		);
}

SizeComputed LogicalSizeSpec::Compute(const SizeComputed *parent, const Flow &flow) const
{
	switch (flow.Orientation)
	{
		case Orientation::Horizontal:
			return PhysicalSizeSpec(Primary, Secondary, Tertiary).Compute(parent);
		case Orientation::Vertical:
			return PhysicalSizeSpec(Secondary, Primary, Tertiary).Compute(parent);
	}
}

SizeComputed SizeSpec::Compute(const SizeComputed *parent, const Flow &flow) const
{
	if (const auto *physical = get_if<PhysicalSizeSpec>(&mValue))
		return physical->Compute(parent);
	else if (const auto *logical = get_if<LogicalSizeSpec>(&mValue))
		return logical->Compute(parent, flow);
	else
		throw bad_variant_access();
}
