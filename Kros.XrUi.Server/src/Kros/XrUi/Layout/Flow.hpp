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

#ifndef Kros_XrUi_Layout_Flow_hpp
#define Kros_XrUi_Layout_Flow_hpp

#include "Axis.hpp"
#include "LinearDirection.hpp"
#include "Orientation.hpp"

#include "Kros/XrUi/Styling/Flow.hpp"

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	class Direction;

	// TODO: Split into FlowSpec and flow.
	
	//! \brief The directions along which content (such as text) is layed out.
	class Flow
	{
		public:
			template <typename T>
			class scalar_proxy
			{
				friend class Flow;

				public:
					constexpr operator T() const;
					constexpr scalar_proxy &operator =(T rhs);
				private:
					double mFactor;
					T &mReference;

					scalar_proxy() = delete;
					constexpr scalar_proxy(const scalar_proxy &) = default;
					constexpr scalar_proxy(scalar_proxy &&) = default;

					constexpr scalar_proxy(double factor, T &reference);
			};

			template <typename T>
			static constexpr scalar_proxy<T> make_proxy(double factor, T &reference);

			template <typename T>
			static constexpr T make_proxy(double factor, T reference);

			static constexpr LinearDirection TertiaryLinearDirection = LinearDirection::Decreasing;

			static const Flow LtrTtb;			//!< Left-to-Right then Top-to-Bottom
			static const Flow RtlTtb;			//!< Right-to-Left then Top-to-Bottom
			static const Flow TtbLtr;			//!< Top-to-Bottom then Left-to-Right
			static const Flow AutoHorizontal;	//!< Preferred Horizontal Flow based on Culture
			static const Flow AutoVertical;		//!< Preferred Vertical Flow based on Culture
			static const Flow Auto;				//!< Preferred Flow based on Culture

			static Direction GetTertiaryPhysicalDirection();

			template <typename V>
			static auto Td(V &&v) -> decltype(Flow::make_proxy(X(std::forward<V>(v)), 1.0));

			template <typename V>
			static auto Ts(V &&v) -> decltype(X(std::forward<V>(v)));

			Orientation Orientation;					//!< The orientation of lines of content (such as text).
			LinearDirection PrimaryLinearDirection;		//!< The direction that a line of content is placed.
			LinearDirection SecondaryLinearDirection;	//!< The direction that lines of content is placed.

			Flow(const Styling::Flow &stylingFlow);
			
			constexpr Flow
			(
				Layout::Orientation orientation,
				LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection
			);

			constexpr LinearDirection GetHorizontalDirection() const;
			constexpr LinearDirection GetVerticalDirection() const;

			Axis GetPhysicalAxis(Axis axis) const;
			Direction GetPhysicalDirection(Axis axis) const;
			Direction GetPrimaryPhysicalDirection() const;
			Direction GetSecondaryPhysicalDirection() const;
			
			Flow GetEffectiveFlow(const Flow &parentFlow) const;

			template <typename T>
			boost::qvm::vec<T, 3> FromPhysicalToLogicalSizeVec(const boost::qvm::vec<T, 3> &physical) const;

			template <typename T>
			boost::qvm::vec<T, 3> FromLogicalToPhysicalSizeVec(const boost::qvm::vec<T, 3> &logical) const;

			template <typename V>
			auto Pd(V &&v) const -> decltype(Flow::make_proxy(1.0, X(std::forward<V>(v))));

			template <typename V>
			auto Sd(V &&v) const -> decltype(Flow::make_proxy(1.0, X(std::forward<V>(v))));

			template <typename V>
			auto Ps(V &&v) const -> decltype(X(std::forward<V>(v)));

			template <typename V>
			auto Ss(V &&v) const -> decltype(X(std::forward<V>(v)));
	};

	inline Flow::Flow(const Styling::Flow &stylingFlow)
	{
		switch (stylingFlow.Orientation)
		{
			case Styling::Orientation::Horizontal:
				Orientation = Layout::Orientation::Horizontal;
				break;
			case Styling::Orientation::Vertical:
				Orientation = Layout::Orientation::Vertical;
				break;
		}
		
		switch (stylingFlow.PrimaryLinearDirection)
		{
			case Styling::LinearDirection::Negative:
				PrimaryLinearDirection = Layout::LinearDirection::Decreasing;
				break;
			case Styling::LinearDirection::Positive:
				PrimaryLinearDirection = Layout::LinearDirection::Increasing;
				break;
		}
		
		switch (stylingFlow.SecondaryLinearDirection)
		{
			case Styling::LinearDirection::Negative:
				SecondaryLinearDirection = Layout::LinearDirection::Decreasing;
				break;
			case Styling::LinearDirection::Positive:
				SecondaryLinearDirection = Layout::LinearDirection::Increasing;
				break;
		}
	}
	
	inline constexpr Flow::Flow
	(
		Layout::Orientation orientation,
		LinearDirection primaryLinearDirection, LinearDirection secondaryLinearDirection
	) :
		Orientation(orientation),
		PrimaryLinearDirection(primaryLinearDirection),
		SecondaryLinearDirection(secondaryLinearDirection)
	{
	}

	inline constexpr const Flow Flow::LtrTtb =
		Flow
		(
			Orientation::Horizontal,
			LinearDirection::Increasing,
			LinearDirection::Decreasing
		);

	inline constexpr const Flow Flow::RtlTtb =
		Flow
		(
			Orientation::Horizontal,
			LinearDirection::Decreasing,
			LinearDirection::Decreasing
		);

	inline constexpr const Flow Flow::TtbLtr =
		Flow
		(
			Orientation::Vertical,
			LinearDirection::Decreasing,
			LinearDirection::Increasing
		);

	inline constexpr const Flow Flow::AutoHorizontal =
		Flow
		(
			Orientation::Horizontal,
			LinearDirection::Auto,
			LinearDirection::Auto
		);

	inline constexpr const Flow Flow::AutoVertical =
		Flow
		(
			Orientation::Vertical,
			LinearDirection::Auto,
			LinearDirection::Auto
		);

	inline constexpr const Flow Flow::Auto =
		Flow
		(
			Orientation::Auto,
			LinearDirection::Auto,
			LinearDirection::Auto
		);

	inline constexpr LinearDirection Flow::GetHorizontalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return PrimaryLinearDirection;
			case Orientation::Vertical:
				return SecondaryLinearDirection;
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::GetHorizontalDirection expects a specific Orientation.");
		}

		throw std::invalid_argument("Invalid enum value.");
	}

	inline constexpr LinearDirection Flow::GetVerticalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return SecondaryLinearDirection;
			case Orientation::Vertical:
				return PrimaryLinearDirection;
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::GetHorizontalDirection expects a specific Orientation.");
		}

		throw std::invalid_argument("Invalid enum value.");
	}
}

#include "Direction.hpp"

namespace Kros::XrUi::Layout
{
	template <typename T>
	inline constexpr Flow::scalar_proxy<T>::scalar_proxy(double factor, T &reference) :
		mFactor(factor), mReference(reference)
	{
	}

	template <typename T>
	inline constexpr Flow::scalar_proxy<T>::operator T() const
	{
		return mFactor * mReference;
	}

	template <typename T>
	inline constexpr Flow::scalar_proxy<T> &Flow::scalar_proxy<T>::operator =(T rhs)
	{
		mReference = rhs/mFactor;
		return *this;
	}

	template <typename T>
	inline constexpr Flow::scalar_proxy<T> Flow::make_proxy(double factor, T &reference)
	{
		return scalar_proxy<T>(factor, reference);
	}

	template <typename T>
	inline constexpr T Flow::make_proxy(double factor, T reference)
	{
		return factor * reference;
	}

	inline Direction Flow::GetTertiaryPhysicalDirection()
	{
		return Direction(Axis::Z, TertiaryLinearDirection);
	}

	inline Axis Flow::GetPhysicalAxis(Axis axis) const
	{
		return GetPhysicalDirection(axis).Axis;
	}

	inline Direction Flow::GetPhysicalDirection(Axis axis) const
	{
		switch (axis)
		{
			case Axis::LogicalPrimary:
				return GetPrimaryPhysicalDirection();
			case Axis::LogicalSecondary:
				return GetSecondaryPhysicalDirection();
			case Axis::LogicalTertiary:
				return GetTertiaryPhysicalDirection();
			case Axis::X:
				return Direction(Axis::X, LinearDirection::Increasing);
			case Axis::Y:
				return Direction(Axis::Y, LinearDirection::Increasing);
			case Axis::Z:
				return Direction(Axis::Z, LinearDirection::Increasing);
		}
	}

	inline Direction Flow::GetPrimaryPhysicalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Direction(Axis::X, PrimaryLinearDirection);
			case Orientation::Vertical:
				return Direction(Axis::Y, PrimaryLinearDirection);
			case Orientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation to get physical Directions.");
		}
	}

	inline Direction Flow::GetSecondaryPhysicalDirection() const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Direction(Axis::Y, SecondaryLinearDirection);
			case Orientation::Vertical:
				return Direction(Axis::X, SecondaryLinearDirection);
			case Orientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation to get physical Directions.");
		}
	}

	inline Flow Flow::GetEffectiveFlow(const Flow &parentFlow) const
	{
		// TODO: Use Culture and don't just assume LtrTtb.

		Flow effectiveFlow = *this;
		
		if (effectiveFlow.Orientation == Layout::Orientation::Auto)
			effectiveFlow.Orientation = parentFlow.Orientation;
		
		// TODO: Support children having different Orientation from parent but have some Auto settings.
		
		switch (effectiveFlow.Orientation)
		{
			case Layout::Orientation::Horizontal:
			{
				if (effectiveFlow.PrimaryLinearDirection == Layout::LinearDirection::Auto)
				{
					if (effectiveFlow.Orientation == parentFlow.Orientation)
						effectiveFlow.PrimaryLinearDirection = parentFlow.PrimaryLinearDirection;
					else
						throw std::logic_error("Internal Kros Error: Having different Layout Flow Orientation for children not yet supported.");
				}
				
				if (effectiveFlow.SecondaryLinearDirection == Layout::LinearDirection::Auto)
				{
					if (effectiveFlow.Orientation == parentFlow.Orientation)
						effectiveFlow.SecondaryLinearDirection = parentFlow.SecondaryLinearDirection;
					else
						throw std::logic_error("Internal Kros Error: Having different Layout Flow Orientation for children not yet supported.");
				}
			}
				break;
			case Layout::Orientation::Vertical:
			{
				if (effectiveFlow.PrimaryLinearDirection == Layout::LinearDirection::Auto)
				{
					if (effectiveFlow.Orientation == parentFlow.Orientation)
						effectiveFlow.PrimaryLinearDirection = parentFlow.PrimaryLinearDirection;
					else
						throw std::logic_error("Internal Kros Error: Having different Layout Flow Orientation for children not yet supported.");
				}
				
				if (effectiveFlow.SecondaryLinearDirection == Layout::LinearDirection::Auto)
				{
					if (effectiveFlow.Orientation == parentFlow.Orientation)
						effectiveFlow.SecondaryLinearDirection = parentFlow.SecondaryLinearDirection;
					else
						throw std::logic_error("Internal Kros Error: Having different Layout Flow Orientation for children not yet supported.");
				}
			}
				break;
			case Layout::Orientation::Auto:
				throw std::invalid_argument("Parent Layout Flow must be fully specified.");
		}
		
		return effectiveFlow;
	}

	template <typename T>
	inline boost::qvm::vec<T, 3> Flow::FromPhysicalToLogicalSizeVec(const boost::qvm::vec<T, 3> &physical) const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return { Ps(physical), Ss(physical), Ts(physical) };
			case Orientation::Vertical:
				return { Ss(physical), Ps(physical), Ts(physical) };
			case Orientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation.");
		}
	}

	template <typename T>
	inline boost::qvm::vec<T, 3> Flow::FromLogicalToPhysicalSizeVec(const boost::qvm::vec<T, 3> &logical) const
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return { X(logical), Y(logical), Z(logical) };
			case Orientation::Vertical:
				return { Y(logical), X(logical), Z(logical) };
			case Orientation::Auto:
				throw std::invalid_argument("The Flow must have a non-automatic Orientation.");
		}
	}

	template <typename V>
	inline auto Flow::Pd(V &&v) const ->
		decltype(Flow::make_proxy(1.0, X(std::forward<V>(v))))
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return make_proxy(double(PrimaryLinearDirection), X(std::forward<V>(v)));
			case Orientation::Vertical:
				return make_proxy(double(PrimaryLinearDirection), Y(std::forward<V>(v)));
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::Pd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto Flow::Sd(V &&v) const ->
		decltype(Flow::make_proxy(1.0, X(std::forward<V>(v))))
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return make_proxy(double(SecondaryLinearDirection), Y(std::forward<V>(v)));
			case Orientation::Vertical:
				return make_proxy(double(SecondaryLinearDirection), X(std::forward<V>(v)));
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::Sd expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto Flow::Ps(V &&v) const ->
		decltype(X(std::forward<V>(v)))
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return X(std::forward<V>(v));
			case Orientation::Vertical:
				return Y(std::forward<V>(v));
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::Ps expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto Flow::Ss(V &&v) const ->
		decltype(X(std::forward<V>(v)))
	{
		switch (Orientation)
		{
			case Orientation::Horizontal:
				return Y(std::forward<V>(v));
			case Orientation::Vertical:
				return X(std::forward<V>(v));
			case Orientation::Auto:
				throw std::invalid_argument("Layout::Flow::Ss expects a specific Orientation.");
		}
	}

	template <typename V>
	inline auto Flow::Td(V &&v) ->
		decltype(Flow::make_proxy(X(std::forward<V>(v)), 1.0))
	{
		return make_proxy(double(TertiaryLinearDirection), Z(std::forward<V>(v)));
	}

	template <typename V>
	inline auto Flow::Ts(V &&v) ->
		decltype(X(std::forward<V>(v)))
	{
		return Z(std::forward<V>(v));
	}
}

#endif
