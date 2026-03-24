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

#ifndef Kros_XrUi_Styling_Flow_hpp
#define Kros_XrUi_Styling_Flow_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/swizzle.hpp>

#include "Axis.hpp"
#include "Direction.hpp"
#include "LinearDirection.hpp"
#include "Orientation.hpp"

namespace Kros::XrUi::Styling
{
	//! \brief The directions along which content (such as text) is layed out horizontally.
	struct HorizontalFlow
	{
		static const HorizontalFlow LtrTtb;	//!< Left-to-Right, then Top-to-Bottom
		static const HorizontalFlow LtrBtt;	//!< Left-to-Right, then Bottom-to-Top
		static const HorizontalFlow RtlTtb;	//!< Right-to-Left, then Top-to-Bottom

		static constexpr Orientation Orientation = Orientation::Horizontal;

		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;

		constexpr HorizontalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);

		constexpr bool operator ==(HorizontalFlow rhs) const;
		constexpr bool operator !=(HorizontalFlow rhs) const;

		size_t hash_code() const;

		constexpr Direction GetPrimaryDirection() const;
		constexpr Direction GetSecondaryDirection() const;
	};

	//! \brief The directions along which content (such as text) is layed out vertically.
	struct VerticalFlow
	{
		static const VerticalFlow TtbLtr;	//!< Top-to-Bottom, then Left-to-Right
		static const VerticalFlow TtbRtl;	//!< Top-to-Bottom, then Right-to-Left

		static constexpr Orientation Orientation = Orientation::Vertical;

		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;

		constexpr VerticalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);

		constexpr bool operator ==(VerticalFlow rhs) const;
		constexpr bool operator !=(VerticalFlow rhs) const;

		size_t hash_code() const;

		constexpr Direction GetPrimaryDirection() const;
		constexpr Direction GetSecondaryDirection() const;
	};

	inline constexpr HorizontalFlow::HorizontalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}

	inline constexpr VerticalFlow::VerticalFlow(LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}

	inline constexpr const HorizontalFlow HorizontalFlow::LtrTtb(LinearDirection::Positive, LinearDirection::Negative);
	inline constexpr const HorizontalFlow HorizontalFlow::LtrBtt(LinearDirection::Positive, LinearDirection::Positive);
	inline constexpr const HorizontalFlow HorizontalFlow::RtlTtb(LinearDirection::Negative, LinearDirection::Negative);

	inline constexpr const VerticalFlow VerticalFlow::TtbLtr(LinearDirection::Negative, LinearDirection::Positive);
	inline constexpr const VerticalFlow VerticalFlow::TtbRtl(LinearDirection::Negative, LinearDirection::Negative);

	inline constexpr bool HorizontalFlow::operator ==(HorizontalFlow rhs) const
	{
		return
			(PrimaryLinearDirection == rhs.PrimaryLinearDirection) and
			(SecondaryLinearDirection == rhs.SecondaryLinearDirection);
	}

	inline constexpr bool HorizontalFlow::operator !=(HorizontalFlow rhs) const
	{
		return
			(PrimaryLinearDirection != rhs.PrimaryLinearDirection) or
			(SecondaryLinearDirection != rhs.SecondaryLinearDirection);
	}

	inline constexpr bool VerticalFlow::operator ==(VerticalFlow rhs) const
	{
		return
			(PrimaryLinearDirection == rhs.PrimaryLinearDirection) and
			(SecondaryLinearDirection == rhs.SecondaryLinearDirection);
	}

	inline constexpr bool VerticalFlow::operator !=(VerticalFlow rhs) const
	{
		return
			(PrimaryLinearDirection != rhs.PrimaryLinearDirection) or
			(SecondaryLinearDirection != rhs.SecondaryLinearDirection);
	}

	inline size_t HorizontalFlow::hash_code() const
	{
		return Utils::combined_hash(PrimaryLinearDirection, SecondaryLinearDirection);
	}

	inline size_t VerticalFlow::hash_code() const
	{
		return Utils::combined_hash(PrimaryLinearDirection, SecondaryLinearDirection);
	}

	//! \brief The directions along which content (such as text) is layed out.
	struct Flow
	{
		static constexpr HorizontalFlow	LtrTtb	= HorizontalFlow::LtrTtb;
		static constexpr HorizontalFlow	LtrBtt	= HorizontalFlow::LtrBtt;
		static constexpr HorizontalFlow	RtlTtb	= HorizontalFlow::RtlTtb;
		static constexpr VerticalFlow	TtbLtr	= VerticalFlow::TtbLtr;
		static constexpr VerticalFlow	TtbRtl	= VerticalFlow::TtbRtl;
		
		static constexpr Axis GetTertiaryAxis();
		static constexpr LinearDirection GetTertiaryLinearDirection();
		static constexpr Direction GetTertiaryDirection();
		
		// TODO: Depth or Depthical?
		static constexpr LinearDirection GetDepthLinearDirection();
		static constexpr Direction GetDepthDirection();
		
		Orientation Orientation;
		LinearDirection PrimaryLinearDirection;
		LinearDirection SecondaryLinearDirection;
		
		constexpr Flow(enum Orientation orientation, LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection);
		
		constexpr Flow(HorizontalFlow other);
		constexpr Flow(VerticalFlow other);
		
		constexpr Axis GetPrimaryAxis() const;
		constexpr Axis GetSecondaryAxis() const;
		
		constexpr LinearDirection GetHorizontalLinearDirection() const;
		constexpr LinearDirection GetVerticalLinearDirection() const;
		
		constexpr Direction GetPrimaryDirection() const;
		constexpr Direction GetSecondaryDirection() const;
		
		constexpr Direction GetDirection(Axis axis) const;
		constexpr Direction GetHorizontalDirection() const;
		constexpr Direction GetVerticalDirection() const;
		
		template <typename T>
		boost::qvm::vec<T, 3> FromLogicalToPhysicalSizeVec(boost::qvm::vec<T, 3> sizeVec) const;
	};
	
	inline constexpr Axis Flow::GetTertiaryAxis()
	{
		return Axis::Z;
	}
	
	inline constexpr LinearDirection Flow::GetTertiaryLinearDirection()
	{
		return GetDepthLinearDirection();
	}
	
	inline constexpr Direction Flow::GetTertiaryDirection()
	{
		return GetDepthDirection();
	}
	
	inline constexpr LinearDirection Flow::GetDepthLinearDirection()
	{
		return GetDepthDirection().LinearDirection;
	}
	
	inline constexpr Direction Flow::GetDepthDirection()
	{
		return Direction::Back;
	}
	
	inline constexpr Flow::Flow(HorizontalFlow other) :
		Flow(Orientation::Horizontal, other.PrimaryLinearDirection, other.SecondaryLinearDirection)
	{
	}
	
	inline constexpr Flow::Flow(VerticalFlow other) :
		Flow(Orientation::Vertical, other.PrimaryLinearDirection, other.SecondaryLinearDirection)
	{
	}
	
	inline constexpr Flow::Flow(enum Orientation orientation, LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection) :
		Orientation(orientation),
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}
	
	inline constexpr Direction HorizontalFlow::GetPrimaryDirection() const
	{
		return Direction { Axis::X, PrimaryLinearDirection };
	}
	
	inline constexpr Direction HorizontalFlow::GetSecondaryDirection() const
	{
		return Direction { Axis::Y, SecondaryLinearDirection };
	}
	
	inline constexpr Direction VerticalFlow::GetPrimaryDirection() const
	{
		return Direction { Axis::Y, PrimaryLinearDirection };
	}
	
	inline constexpr Direction VerticalFlow::GetSecondaryDirection() const
	{
		return Direction { Axis::X, SecondaryLinearDirection };
	}
	
	inline constexpr Axis Flow::GetPrimaryAxis() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Axis::X;
			case Orientation::Vertical:
				return Axis::Y;
		}
	}
	
	inline constexpr Axis Flow::GetSecondaryAxis() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Axis::Y;
			case Orientation::Vertical:
				return Axis::X;
		}
	}
	
	inline constexpr Direction Flow::GetPrimaryDirection() const
	{
		return Direction { GetPrimaryAxis(), PrimaryLinearDirection };
	}
	
	inline constexpr Direction Flow::GetSecondaryDirection() const
	{
		return Direction { GetSecondaryAxis(), SecondaryLinearDirection };
	}
	
	inline constexpr LinearDirection Flow::GetHorizontalLinearDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return PrimaryLinearDirection;
			case Orientation::Vertical:
				return SecondaryLinearDirection;
		}
	}
	
	inline constexpr LinearDirection Flow::GetVerticalLinearDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return SecondaryLinearDirection;
			case Orientation::Vertical:
				return PrimaryLinearDirection;
		}
	}
	
	inline constexpr Direction Flow::GetDirection(Axis axis) const
	{
		switch (axis)
		{
			case Axis::X:
				return GetHorizontalDirection();
			case Axis::Y:
				return GetVerticalDirection();
			case Axis::Z:
				return Direction::Back;
			default:
				throw std::logic_error("Invalid Axis Value");
		}
	}
	
	inline constexpr Direction Flow::GetHorizontalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return GetPrimaryDirection();
			case Orientation::Vertical:
				return GetSecondaryDirection();
		}
	}
	
	inline constexpr Direction Flow::GetVerticalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return GetSecondaryDirection();
			case Orientation::Vertical:
				return GetPrimaryDirection();
		}
	}
	
	template <typename T>
	inline boost::qvm::vec<T, 3> Flow::FromLogicalToPhysicalSizeVec(boost::qvm::vec<T, 3> sizeVec) const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return sizeVec;
			case Orientation::Vertical:
				return YXZ(sizeVec);
		}
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::HorizontalFlow>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::HorizontalFlow &obj)
		{
			return obj.hash_code();
		}
	};

	template <>
	struct hash<Kros::XrUi::Styling::VerticalFlow>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::VerticalFlow &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
