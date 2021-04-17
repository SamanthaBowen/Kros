#include "FramingFacesSpec.hpp"

using namespace std;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;

namespace
{
	template <typename T>
	variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> CascadeImpl
	(
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &value,
		const std::variant<BoxFaces3d<T>, LogicalBoxFaces3d<T>> &upper
	)
	{
		if (const auto *physical = get_if<BoxFaces3d<T>>(&value))
		{
			if (const auto *upperPhysical = get_if<BoxFaces3d<T>>(&upper))
			{
				return
					BoxFaces3d<T>
					{
						physical->Left.Cascade(upperPhysical->Left),
						physical->Right.Cascade(upperPhysical->Right),
						physical->Bottom.Cascade(upperPhysical->Bottom),
						physical->Top.Cascade(upperPhysical->Top),
						physical->Back.Cascade(upperPhysical->Back),
						physical->Front.Cascade(upperPhysical->Front)
					};
			}
			else if (const auto *upperLogical = get_if<LogicalBoxFaces3d<T>>(&upper))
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
							physical->Back.Cascade(upperLogical->Back),
							physical->Front.Cascade(upperLogical->Front)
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
							upperLogical->PrimaryPrevious, upperLogical->PrimaryNext,
							upperLogical->SecondaryPrevious, upperLogical->SecondaryNext,
							physical->Back.Cascade(upperLogical->Back),
							physical->Front.Cascade(upperLogical->Front)
						};
				}
				else
					throw invalid_argument("Can not cascade a specified logical framing faces onto a partially specified physical framing faces.");
			}
		}
		else if (const auto *logical = get_if<LogicalBoxFaces3d<T>>(&value))
		{
			if (const auto *upperPhysical = get_if<BoxFaces3d<T>>(&upper))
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
							logical->Back.Cascade(upperPhysical->Back),
							logical->Front.Cascade(upperPhysical->Front)
						};
				}
				else if
				(
					(upperPhysical->Left == upperPhysical->Right) and
					(upperPhysical->Bottom == upperPhysical->Top) and
					(upperPhysical->Left == upperPhysical->Bottom)
				)
				{
					return
						LogicalBoxFaces3d<T>
						{
							logical->PrimaryPrevious.Cascade(upperPhysical->Left),
							logical->PrimaryNext.Cascade(upperPhysical->Left),
							logical->SecondaryPrevious.Cascade(upperPhysical->Left),
							logical->SecondaryNext.Cascade(upperPhysical->Left),
							logical->Back.Cascade(upperPhysical->Back),
							logical->Front.Cascade(upperPhysical->Front)
						};
				}
				else
					throw invalid_argument("Can not cascade a specified physical framing faces onto a partially specified logical framing faces.");
			}
			else if (const auto *upperLogical = get_if<LogicalBoxFaces3d<T>>(&upper))
			{
				return
					LogicalBoxFaces3d<T>
					{
						logical->PrimaryPrevious.Cascade(upperLogical->PrimaryPrevious),
						logical->PrimaryNext.Cascade(upperLogical->PrimaryNext),
						logical->SecondaryPrevious.Cascade(upperLogical->SecondaryPrevious),
						logical->SecondaryNext.Cascade(upperLogical->SecondaryNext),
						logical->Back.Cascade(upperLogical->Back),
						logical->Front.Cascade(upperLogical->Front)
					};
			}
		}

		throw bad_variant_access();
	}
}

FramingFacesThicknessSpec FramingFacesThicknessSpec::Cascade(const FramingFacesThicknessSpec &upper) const
{
	const auto &cascaded = CascadeImpl(mValue, upper.mValue);

	if (const auto *physical = get_if<BoxFaces3d<LengthSpec>>(&cascaded))
		return *physical;
	else if (const auto *logical = get_if<LogicalBoxFaces3d<LengthSpec>>(&cascaded))
		return *logical;
	
	throw bad_variant_access();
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

FramingFacesVisibilitySpec FramingFacesVisibilitySpec::Cascade(const FramingFacesVisibilitySpec &upper) const
{
	const auto &cascaded = CascadeImpl(mValue, upper.mValue);

	if (const auto *physical = get_if<BoxFaces3d<FramingVisibilitySpec>>(&cascaded))
		return *physical;
	else if (const auto *logical = get_if<LogicalBoxFaces3d<FramingVisibilitySpec>>(&cascaded))
		return *logical;
	
	throw bad_variant_access();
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

FramingFacesSpec FramingFacesSpec::Cascade(const FramingFacesSpec &upper) const
{
	return
		FramingFacesSpec
		{
			Thickness.Cascade(upper.Thickness),
			Visibility.Cascade(upper.Visibility)
		};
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
