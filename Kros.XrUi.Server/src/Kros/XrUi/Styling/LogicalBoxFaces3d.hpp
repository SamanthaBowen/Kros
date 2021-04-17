#ifndef Kros_XrUi_Styling_LogicalBoxFaces3d_hpp
#define Kros_XrUi_Styling_LogicalBoxFaces3d_hpp

#include <Kros/Utils/Geometry/BoxFaces3d.hpp>
#include "Flow.hpp"

namespace Kros::XrUi::Styling
{
	template <typename T>
	struct LogicalBoxFaces3d
	{
		T PrimaryPrevious;
		T PrimaryNext;
		T SecondaryPrevious;
		T SecondaryNext;
		T Back;
		T Front;

		constexpr bool operator ==(const LogicalBoxFaces3d &rhs) const;
		constexpr bool operator !=(const LogicalBoxFaces3d &rhs) const;

		constexpr Utils::Geometry::BoxFaces3d<T> GetPhysical(Flow flow) const;
	};

	template <typename T>
	inline constexpr bool LogicalBoxFaces3d<T>::operator ==(const LogicalBoxFaces3d &rhs) const
	{
		return
			(PrimaryPrevious == rhs.PrimaryPrevious) and
			(PrimaryNext == rhs.PrimaryNext) and
			(SecondaryPrevious == rhs.SecondaryPrevious) and
			(SecondaryNext == rhs.SecondaryNext) and
			(Back == rhs.Back) and
			(Front == rhs.Front);
	}

	template <typename T>
	inline constexpr bool LogicalBoxFaces3d<T>::operator !=(const LogicalBoxFaces3d &rhs) const
	{
		return !(*this == rhs);
	}

	template <typename T>
	inline constexpr Utils::Geometry::BoxFaces3d<T> LogicalBoxFaces3d<T>::GetPhysical(Flow flow) const
	{
		T left, right;
		T bottom, top;

		switch (flow.Orientation)
		{
			case Orientation::Horizontal:
			{
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Negative:
						left = PrimaryNext;
						right = PrimaryPrevious;
						break;
					case LinearDirection::Positive:
						left = PrimaryPrevious;
						right = PrimaryNext;
						break;
				}

				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Negative:
						bottom = SecondaryNext;
						top = SecondaryPrevious;
						break;
					case LinearDirection::Positive:
						bottom = SecondaryPrevious;
						top = SecondaryNext;
						break;
				}
			}
				break;
			case Orientation::Vertical:
			{
				switch (flow.PrimaryLinearDirection)
				{
					case LinearDirection::Negative:
						bottom = PrimaryNext;
						top = PrimaryPrevious;
						break;
					case LinearDirection::Positive:
						bottom = PrimaryPrevious;
						top = PrimaryNext;
						break;
				}

				switch (flow.SecondaryLinearDirection)
				{
					case LinearDirection::Negative:
						left = SecondaryNext;
						right = SecondaryPrevious;
						break;
					case LinearDirection::Positive:
						left = SecondaryPrevious;
						right = SecondaryNext;
						break;
				}
			}
				break;
		}

		return
			Utils::Geometry::BoxFaces3d<T>
			{
				left, right,
				bottom, top,
				Back, Front
			};
	}
}

#endif
