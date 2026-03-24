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

#include "FramingFacesSpec.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

namespace
{
	template <typename T>
	variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> GetCascadedImpl
	(
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const BoxFaces3d<T> &upper
	)
	{
		if (const auto *physical = get_if<BoxFaces3d<T>>(&value))
		{
			return
				BoxFaces3d<T>
				{
					physical->Left.GetCascaded(upper.Left),
					physical->Right.GetCascaded(upper.Right),
					physical->Bottom.GetCascaded(upper.Bottom),
					physical->Top.GetCascaded(upper.Top),
					physical->Back.GetCascaded(upper.Back),
					physical->Front.GetCascaded(upper.Front)
				};
		}
		else if (const auto *logical = get_if<LogicalBoxFaces3d<T>>(&value))
		{
			if
			(
				(logical->PrimaryPrevious != T::Unspecified) and
				(logical->PrimaryNext != T::Unspecified) and
				(logical->SecondaryPrevious != T::Unspecified) and
				(logical->SecondaryNext != T::Unspecified)
			)
			{
				return
					LogicalBoxFaces3d<T>
					{
						logical->PrimaryPrevious, logical->PrimaryNext,
						logical->SecondaryPrevious, logical->SecondaryNext,
						logical->Back.GetCascaded(upper.Back),
						logical->Front.GetCascaded(upper.Front)
					};
			}
			else if
			(
				(upper.Left == upper.Right) and
				(upper.Bottom == upper.Top) and
				(upper.Left == upper.Bottom)
			)
			{
				return
					LogicalBoxFaces3d<T>
					{
						logical->PrimaryPrevious.GetCascaded(upper.Left),
						logical->PrimaryNext.GetCascaded(upper.Left),
						logical->SecondaryPrevious.GetCascaded(upper.Left),
						logical->SecondaryNext.GetCascaded(upper.Left),
						logical->Back.GetCascaded(upper.Back),
						logical->Front.GetCascaded(upper.Front)
					};
			}
			else
				throw invalid_argument("Can not cascade a specified physical framing faces onto a partially specified logical framing faces.");
		}

		throw bad_variant_access();
	}

	template <typename T>
	void CascadeImpl
	(
		std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const BoxFaces3d<T> &upper
	)
	{
		if (auto *physical = get_if<BoxFaces3d<T>>(&value))
		{
			value =
				BoxFaces3d<T>
				{
					physical->Left.GetCascaded(upper.Left),
					physical->Right.GetCascaded(upper.Right),
					physical->Bottom.GetCascaded(upper.Bottom),
					physical->Top.GetCascaded(upper.Top),
					physical->Back.GetCascaded(upper.Back),
					physical->Front.GetCascaded(upper.Front)
				};
			return;
		}
		else if (auto *logical = get_if<LogicalBoxFaces3d<T>>(&value))
		{
			if
			(
				(logical->PrimaryPrevious != T::Unspecified) and
				(logical->PrimaryNext != T::Unspecified) and
				(logical->SecondaryPrevious != T::Unspecified) and
				(logical->SecondaryNext != T::Unspecified)
			)
			{
				logical->Back.Cascade(upper.Back);
				logical->Front.Cascade(upper.Front);
			}
			else if
			(
				(upper.Left == upper.Right) and
				(upper.Bottom == upper.Top) and
				(upper.Left == upper.Bottom)
			)
			{
				logical->PrimaryPrevious.Cascade(upper.Left);
				logical->PrimaryNext.Cascade(upper.Left);
				logical->SecondaryPrevious.Cascade(upper.Left);
				logical->SecondaryNext.Cascade(upper.Left);
				logical->Back.Cascade(upper.Back);
				logical->Front.Cascade(upper.Front);
			}
			else
				throw invalid_argument("Can not cascade a specified physical framing faces onto a partially specified logical framing faces.");

			return;
		}

		throw bad_variant_access();
	}

	template <typename T>
	variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> GetCascadedImpl
	(
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const LogicalBoxFaces3d<T> &upper
	)
	{
		if (const auto *physical = get_if<BoxFaces3d<T>>(&value))
		{
			if
			(
				(physical->Left != T::Unspecified) and
				(physical->Right != T::Unspecified) and
				(physical->Bottom != T::Unspecified) and
				(physical->Top != T::Unspecified)
			)
			{
				return
					BoxFaces3d<T>
					{
						physical->Left, physical->Right, physical->Bottom, physical->Top,
						physical->Back.GetCascaded(upper.Back),
						physical->Front.GetCascaded(upper.Front)
					};
			}
			else if
			(
				(physical->Left == T::Unspecified) and
				(physical->Right == T::Unspecified) and
				(physical->Bottom == T::Unspecified) and
				(physical->Top == T::Unspecified)
			)
			{
				return
					LogicalBoxFaces3d<T>
					{
						upper.PrimaryPrevious, upper.PrimaryNext,
						upper.SecondaryPrevious, upper.SecondaryNext,
						physical->Back.GetCascaded(upper.Back),
						physical->Front.GetCascaded(upper.Front)
					};
			}
			else
				throw invalid_argument("Can not cascade a specified logical framing faces onto a partially specified physical framing faces.");
		}
		else if (const auto *logical = get_if<LogicalBoxFaces3d<T>>(&value))
		{
			return
				LogicalBoxFaces3d<T>
				{
					logical->PrimaryPrevious.GetCascaded(upper.PrimaryPrevious),
					logical->PrimaryNext.GetCascaded(upper.PrimaryNext),
					logical->SecondaryPrevious.GetCascaded(upper.SecondaryPrevious),
					logical->SecondaryNext.GetCascaded(upper.SecondaryNext),
					logical->Back.GetCascaded(upper.Back),
					logical->Front.GetCascaded(upper.Front)
				};
		}

		throw bad_variant_access();
	}

	template <typename T>
	void CascadeImpl
	(
		std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const LogicalBoxFaces3d<T> &upper
	)
	{
		if (auto *physical = get_if<BoxFaces3d<T>>(&value))
		{
			if
			(
				(physical->Left != T::Unspecified) and
				(physical->Right != T::Unspecified) and
				(physical->Bottom != T::Unspecified) and
				(physical->Top != T::Unspecified)
			)
			{
				physical->Back.Cascade(upper.Back);
				physical->Front.Cascade(upper.Front);
			}
			else if
			(
				(physical->Left == T::Unspecified) and
				(physical->Right == T::Unspecified) and
				(physical->Bottom == T::Unspecified) and
				(physical->Top == T::Unspecified)
			)
			{
				value =
					LogicalBoxFaces3d<T>
					{
						upper.PrimaryPrevious, upper.PrimaryNext,
						upper.SecondaryPrevious, upper.SecondaryNext,
						physical->Back.GetCascaded(upper.Back),
						physical->Front.GetCascaded(upper.Front)
					};
			}
			else
				throw invalid_argument("Can not cascade a specified logical framing faces onto a partially specified physical framing faces.");

			return;
		}
		else if (auto *logical = get_if<LogicalBoxFaces3d<T>>(&value))
		{
			logical->PrimaryPrevious.Cascade(upper.PrimaryPrevious);
			logical->PrimaryNext.Cascade(upper.PrimaryNext);
			logical->SecondaryPrevious.Cascade(upper.SecondaryPrevious);
			logical->SecondaryNext.Cascade(upper.SecondaryNext);
			logical->Back.Cascade(upper.Back);
			logical->Front.Cascade(upper.Front);
			return;
		}

		throw bad_variant_access();
	}

	template <typename T>
	variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> GetCascadedImpl
	(
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &upper
	)
	{
		if (const auto *upperPhysical = get_if<BoxFaces3d<T>>(&upper))
			return GetCascadedImpl(value, *upperPhysical);
		else if (const auto *upperLogical = get_if<LogicalBoxFaces3d<T>>(&upper))
			return GetCascadedImpl(value, *upperLogical);

		throw bad_variant_access();
	}

	template <typename T>
	void CascadeImpl
	(
		std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &upper
	)
	{
		if (const auto *upperPhysical = get_if<BoxFaces3d<T>>(&upper))
		{
			CascadeImpl(value, *upperPhysical);
			return;
		}
		else if (const auto *upperLogical = get_if<LogicalBoxFaces3d<T>>(&upper))
		{
			CascadeImpl(value, *upperLogical);
			return;
		}

		throw bad_variant_access();
	}
}

FramingFacesThicknessSpec FramingFacesThicknessSpec::GetCascaded(const FramingFacesThicknessSpec &upper) const
{
	const auto &cascaded = GetCascadedImpl(mValue, upper.mValue);

	if (const auto *physical = get_if<BoxFaces3d<LengthSpec>>(&cascaded))
		return *physical;
	else if (const auto *logical = get_if<LogicalBoxFaces3d<LengthSpec>>(&cascaded))
		return *logical;
	
	throw bad_variant_access();
}

void FramingFacesThicknessSpec::Cascade(const FramingFacesThicknessSpec &upper)
{
	CascadeImpl(mValue, upper.mValue);
}

BoxFaces3d<Length> FramingFacesThicknessSpec::Compute(const BoxFaces3d<Length> &parent, Flow flow) const
{
	if (const auto *physical = get_if<BoxFaces3d<LengthSpec>>(&mValue))
	{
		return
			{
				physical->Left.Compute(parent.Left),
				physical->Right.Compute(parent.Right),
				physical->Bottom.Compute(parent.Bottom),
				physical->Top.Compute(parent.Top),
				physical->Back.Compute(parent.Back),
				physical->Front.Compute(parent.Front),
			};
	}
	else if (const auto *logical = get_if<LogicalBoxFaces3d<LengthSpec>>(&mValue))
	{
		const auto physical = logical->GetPhysical(flow);

		return
			{
				physical.Left.Compute(parent.Left),
				physical.Right.Compute(parent.Right),
				physical.Bottom.Compute(parent.Bottom),
				physical.Top.Compute(parent.Top),
				physical.Back.Compute(parent.Back),
				physical.Front.Compute(parent.Front),
			};
	}

	throw bad_variant_access();
}

BoxFaces3d<Length> FramingFacesThicknessSpec::Compute(nullopt_t parent, Flow flow) const
{
	if (const auto *physical = get_if<BoxFaces3d<LengthSpec>>(&mValue))
	{
		return
			{
				physical->Left.Compute(parent),
				physical->Right.Compute(parent),
				physical->Bottom.Compute(parent),
				physical->Top.Compute(parent),
				physical->Back.Compute(parent),
				physical->Front.Compute(parent),
			};
	}
	else if (const auto *logical = get_if<LogicalBoxFaces3d<LengthSpec>>(&mValue))
	{
		const auto physical = logical->GetPhysical(flow);

		return
			{
				physical.Left.Compute(parent),
				physical.Right.Compute(parent),
				physical.Bottom.Compute(parent),
				physical.Top.Compute(parent),
				physical.Back.Compute(parent),
				physical.Front.Compute(parent),
			};
	}

	throw bad_variant_access();
}

FramingFacesVisibilitySpec FramingFacesVisibilitySpec::GetCascaded(const FramingFacesVisibilitySpec &upper) const
{
	const auto &cascaded = GetCascadedImpl(mValue, upper.mValue);

	if (const auto *physical = get_if<BoxFaces3d<FramingVisibilitySpec>>(&cascaded))
		return *physical;
	else if (const auto *logical = get_if<LogicalBoxFaces3d<FramingVisibilitySpec>>(&cascaded))
		return *logical;
	
	throw bad_variant_access();
}

void FramingFacesVisibilitySpec::Cascade(const FramingFacesVisibilitySpec &upper)
{
	CascadeImpl(mValue, upper.mValue);
}

BoxFaces3d<bool> FramingFacesVisibilitySpec::Compute(const BoxFaces3d<bool> &parent, Flow flow) const
{
	if (const auto *physical = get_if<BoxFaces3d<FramingVisibilitySpec>>(&mValue))
	{
		return
			{
				physical->Left.Compute(parent.Left),
				physical->Right.Compute(parent.Right),
				physical->Bottom.Compute(parent.Bottom),
				physical->Top.Compute(parent.Top),
				physical->Back.Compute(parent.Back),
				physical->Front.Compute(parent.Front),
			};
	}
	else if (const auto *logical = get_if<LogicalBoxFaces3d<FramingVisibilitySpec>>(&mValue))
	{
		const auto physical = logical->GetPhysical(flow);

		return
			{
				physical.Left.Compute(parent.Left),
				physical.Right.Compute(parent.Right),
				physical.Bottom.Compute(parent.Bottom),
				physical.Top.Compute(parent.Top),
				physical.Back.Compute(parent.Back),
				physical.Front.Compute(parent.Front),
			};
	}

	throw bad_variant_access();
}

BoxFaces3d<bool> FramingFacesVisibilitySpec::Compute(nullopt_t parent, Flow flow) const
{
	if (const auto *physical = get_if<BoxFaces3d<FramingVisibilitySpec>>(&mValue))
	{
		return
			{
				physical->Left.Compute(parent),
				physical->Right.Compute(parent),
				physical->Bottom.Compute(parent),
				physical->Top.Compute(parent),
				physical->Back.Compute(parent),
				physical->Front.Compute(parent),
			};
	}
	else if (const auto *logical = get_if<LogicalBoxFaces3d<FramingVisibilitySpec>>(&mValue))
	{
		const auto physical = logical->GetPhysical(flow);

		return
			{
				physical.Left.Compute(parent),
				physical.Right.Compute(parent),
				physical.Bottom.Compute(parent),
				physical.Top.Compute(parent),
				physical.Back.Compute(parent),
				physical.Front.Compute(parent),
			};
	}

	throw bad_variant_access();
}

FramingFacesSpec FramingFacesSpec::GetCascaded(const FramingFacesSpec &upper) const
{
	return
		FramingFacesSpec
		{
			Thickness.GetCascaded(upper.Thickness),
			Visibility.GetCascaded(upper.Visibility)
		};
}

void FramingFacesSpec::Cascade(const FramingFacesSpec &upper)
{
	Thickness.Cascade(upper.Thickness);
	Visibility.Cascade(upper.Visibility);
}

FramingFaces FramingFacesSpec::Compute(const FramingFaces *parent, Flow flow) const
{
	if (parent)
	{
		return
			FramingFaces
			{
				Thickness.Compute(parent->GetThickness(), flow),
				Visibility.Compute(parent->GetVisibility(), flow)
			};
	}
	else
	{
		return
			FramingFaces
			{
				Thickness.Compute(nullopt, flow),
				Visibility.Compute(nullopt, flow)
			};
	}
}
