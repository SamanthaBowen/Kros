#ifndef Unicorn_Xr_Flow_ContentDirection_hpp
#define Unicorn_Xr_Flow_ContentDirection_hpp

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>

#include "ContentAxis.hpp"
#include "ContentLinearDirection.hpp"
#include "ContentOrientation.hpp"

namespace Unicorn::Xr::Flow
{
	class ContentFlow;

	inline constexpr ContentAxis GetComplimentaryAxis(ContentAxis axis)
	{
		switch (axis)
		{
			case ContentAxis::LogicalPrimary:
				return ContentAxis::LogicalSecondary;
			case ContentAxis::LogicalSecondary:
				return ContentAxis::LogicalPrimary;
			case ContentAxis::X:
				return ContentAxis::Y;
			case ContentAxis::Y:
				return ContentAxis::X;
			case ContentAxis::LogicalTertiary:
			case ContentAxis::Z:
				throw std::logic_error("The Logical Tertiary axis and Z axis has no complimentary axis.");
		}
	}

	//! \brief A culture-neutral direction.
	class ContentDirection
	{
		public:
			static const ContentDirection Up;			//!< The physcial/visual up direction.
			static const ContentDirection Down;			//!< The physcial/visual down direction.
			static const ContentDirection Left;			//!< The physcial/visual left direction.
			static const ContentDirection Right;		//!< The physcial/visual right direction.

			static const ContentDirection Front;		//!< The physcial/visual front direction.
			static const ContentDirection Back;			//!< The physcial/visual back direction.

			static const ContentDirection Previous;		//!< The logical previous direction.
			static const ContentDirection Next;			//!< The logical next direction.
			static const ContentDirection PreviousLine;	//!< The logical previous line direction.
			static const ContentDirection NextLine;		//!< The logical next line direction.

			ContentAxis Axis;							//! \brief The axis along which the direction points.
			ContentLinearDirection LinearDirection;		//! \brief The direction along the axis.

			constexpr ContentDirection
			(
				ContentAxis axis,
				ContentLinearDirection linearDirection
			) :
				Axis(axis),
				LinearDirection(linearDirection)
			{
			}

			boost::qvm::vec<double, 3> GetUnitVec() const;
			boost::qvm::vec<double, 3> GetUnitVec(ContentFlow flow) const;
			boost::qvm::vec<double, 3> GetPositiveUnitVec() const;
			boost::qvm::vec<double, 3> GetPositiveUnitVec(ContentFlow flow) const;
			boost::qvm::vec<bool, 3> GetPositiveMaskVec() const;
			boost::qvm::vec<bool, 3> GetPositiveMaskVec(ContentFlow flow) const;
			ContentOrientation GetOrientation(ContentFlow flow) const;

			ContentDirection GetLogicalDirection(ContentFlow flow) const;
			ContentDirection GetPhysicalDirection(ContentFlow flow) const;

			template <typename T>
			T GetDirectedComponentOf(const boost::qvm::vec<T, 3> &v) const;

			template <typename T>
			T GetAxisAlignedComponentOf(const boost::qvm::vec<T, 3> &v) const;

			template <typename T>
			T &GetAxisAlignedComponentOf(boost::qvm::vec<T, 3> &v) const;
	};
}

#include "ContentFlow.hpp"

namespace Unicorn::Xr::Flow
{
	inline constexpr const ContentDirection ContentDirection::Up =
		ContentDirection
		(
			ContentAxis::Y,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentDirection ContentDirection::Down =
		ContentDirection
		(
			ContentAxis::Y,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Left =
		ContentDirection
		(
			ContentAxis::X,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Right =
		ContentDirection
		(
			ContentAxis::X,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentDirection ContentDirection::Front =
		ContentDirection
		(
			ContentAxis::Z,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentDirection ContentDirection::Back =
		ContentDirection
		(
			ContentAxis::Z,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Previous =
		ContentDirection
		(
			ContentAxis::LogicalPrimary,
			ContentLinearDirection::Decreasing
		);

	inline constexpr const ContentDirection ContentDirection::Next =
		ContentDirection
		(
			ContentAxis::LogicalPrimary,
			ContentLinearDirection::Increasing
		);

	inline constexpr const ContentDirection ContentDirection::PreviousLine =
			ContentDirection
			(
				ContentAxis::LogicalSecondary,
				ContentLinearDirection::Decreasing
			);

	inline constexpr const ContentDirection ContentDirection::NextLine =
		ContentDirection
		(
			ContentAxis::LogicalSecondary,
			ContentLinearDirection::Increasing
		);

	inline boost::qvm::vec<double, 3> ContentDirection::GetUnitVec() const
	{
		switch (Axis)
		{
			case ContentAxis::X:
				return {double(LinearDirection), 0, 0};
			case ContentAxis::Y:
				return {0, double(LinearDirection), 0};
			case ContentAxis::Z:
				return {0, 0, double(LinearDirection)};
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentDirection::GetUnitVec(ContentFlow flow) const
	{
		return GetPhysicalDirection(flow).GetUnitVec();
	}

	inline boost::qvm::vec<double, 3> ContentDirection::GetPositiveUnitVec() const
	{
		switch (Axis)
		{
			case ContentAxis::X:
				return {1, 0, 0};
			case ContentAxis::Y:
				return {0, 1, 0};
			case ContentAxis::Z:
				return {0, 0, 1};
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<double, 3> ContentDirection::GetPositiveUnitVec(ContentFlow flow) const
	{
		return GetPhysicalDirection(flow).GetPositiveUnitVec();
	}

	inline boost::qvm::vec<bool, 3> ContentDirection::GetPositiveMaskVec() const
	{
		switch (Axis)
		{
			case ContentAxis::X:
				return {true, false, false};
			case ContentAxis::Y:
				return {false, true, false};
			case ContentAxis::Z:
				return {false, false, true};
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				throw std::logic_error("Without a known Flow, the Direction must be physical.");
		}
	}

	inline boost::qvm::vec<bool, 3> ContentDirection::GetPositiveMaskVec(ContentFlow flow) const
	{
		return GetPhysicalDirection(flow).GetPositiveMaskVec();
	}

	inline ContentOrientation ContentDirection::GetOrientation(ContentFlow flow) const
	{
		switch (Axis)
		{
			case ContentAxis::LogicalPrimary:
				return flow.Orientation;
				break;
			case ContentAxis::LogicalSecondary:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return ContentOrientation::Vertical;
					case ContentOrientation::Vertical:
						return ContentOrientation::Horizontal;
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentDirection::GetLogicalDirection expects an exact Content Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case ContentAxis::X:
				return ContentOrientation::Horizontal;
			case ContentAxis::Y:
				return ContentOrientation::Vertical;
			case ContentAxis::LogicalTertiary:
			case ContentAxis::Z:
				throw std::invalid_argument("Z Direction is neither horizontal nor vertical.");
		}

		throw std::logic_error("Invalid Flow Direction Axis (not listed in enum)");
	}

	inline ContentDirection ContentDirection::GetLogicalDirection(ContentFlow flow) const
	{
		switch (Axis)
		{
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				return *this;
				break;
			case ContentAxis::X:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							ContentDirection
							(
								ContentAxis::LogicalPrimary,
								ContentLinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Vertical:
						return
							ContentDirection
							(
								ContentAxis::LogicalSecondary,
								ContentLinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentDirection::GetLogicalDirection expects an exact Content Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case ContentAxis::Y:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							ContentDirection
							(
								ContentAxis::LogicalSecondary,
								ContentLinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Vertical:
						return
							ContentDirection
							(
								ContentAxis::LogicalPrimary,
								ContentLinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentDirection::GetLogicalDirection expects an exact Content Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case ContentAxis::Z:
				return
					ContentDirection
					(
						ContentAxis::LogicalTertiary,
						ContentLinearDirection(-int8_t(LinearDirection))
					);
				break;
		}

		throw std::logic_error("Invalid Flow Direction Axis (not listed in enum)");
	}

	inline ContentDirection ContentDirection::GetPhysicalDirection(ContentFlow flow) const
	{
		switch (Axis)
		{
			case ContentAxis::X:
			case ContentAxis::Y:
			case ContentAxis::Z:
				return *this;
				break;
			case ContentAxis::LogicalPrimary:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							ContentDirection
							(
								ContentAxis::X,
								ContentLinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Vertical:
						return
							ContentDirection
							(
								ContentAxis::Y,
								ContentLinearDirection(int8_t(flow.PrimaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentDirection::GetPhysicalDirection expects an exact Content Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case ContentAxis::LogicalSecondary:
				switch (flow.Orientation)
				{
					case ContentOrientation::Horizontal:
						return
							ContentDirection
							(
								ContentAxis::Y,
								ContentLinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Vertical:
						return
							ContentDirection
							(
								ContentAxis::X,
								ContentLinearDirection(int8_t(flow.SecondaryLinearDirection) * int8_t(LinearDirection))
							);
					case ContentOrientation::Auto:
						throw std::invalid_argument("ContentDirection::GetPhysicalDirection expects an exact Content Flow.");
				}

				throw std::invalid_argument("Invalid Flow Orientation enum value");
				break;
			case ContentAxis::LogicalTertiary:
				return
					ContentDirection
					(
						ContentAxis::Z,
						ContentLinearDirection(-int8_t(LinearDirection))
					);
				break;
		}

		throw std::logic_error("Invalid Flow Direction Axis (not listed in enum)");
	}

	template <typename T>
	inline T ContentDirection::GetDirectedComponentOf(const boost::qvm::vec<T, 3> &v) const
	{
		return int8_t(LinearDirection) * GetAxisAlignedComponentOf(v);
	}

	template <typename T>
	inline T ContentDirection::GetAxisAlignedComponentOf(const boost::qvm::vec<T, 3> &v) const
	{
		switch (Axis)
		{
			case ContentAxis::X:
				return boost::qvm::X(v);
			case ContentAxis::Y:
				return boost::qvm::Y(v);
			case ContentAxis::Z:
				return boost::qvm::Z(v);
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				throw std::invalid_argument("ContentDirection::GetAxisAlignedComponentOf only works on Physical Axises.");
		}

		throw std::logic_error("Invalid Flow Direction Axis (not listed in enum)");
	}

	template <typename T>
	inline T &ContentDirection::GetAxisAlignedComponentOf(boost::qvm::vec<T, 3> &v) const
	{
		switch (Axis)
		{
			case ContentAxis::X:
				return boost::qvm::X(v);
			case ContentAxis::Y:
				return boost::qvm::Y(v);
			case ContentAxis::Z:
				return boost::qvm::Z(v);
			case ContentAxis::LogicalPrimary:
			case ContentAxis::LogicalSecondary:
			case ContentAxis::LogicalTertiary:
				throw std::logic_error("ContentDirection::GetAxisAlignedComponentOf only works on Physical Axises.");
		}

		throw std::logic_error("Invalid Flow Direction Axis (not listed in enum)");
	}
}

#endif
