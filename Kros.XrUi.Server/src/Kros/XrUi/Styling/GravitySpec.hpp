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

#ifndef Kros_XrUi_Styling_GravitySpec_hpp
#define Kros_XrUi_Styling_GravitySpec_hpp

#include "Gravity.hpp"

namespace Kros::XrUi::Styling
{
	enum class AxisMode
	{
		Physical,	//!< Always use X as Primary, Y as Secondary, Z as Tertiary.
		Logical,
	};

	//! \brief A specification of Gravity.
	class GravitySpec
	{
		public:
			static const GravitySpec Unspecified;
			static constexpr Gravity CenterCenter	= Gravity::CenterCenter;
			static constexpr Gravity CenterBack		= Gravity::CenterBack;

			/*!
				\brief Center along the front-back axis, and horizontally and vertically place at the start of the content Flow.

				For English text, this would be placed Left and Top, while centered along the front-back axis.
			*/
			static const GravitySpec StartCenter;

			/*!
				\brief Place towards the back, and horizontally and vertically place at the start of the content Flow.

				For English text, this would be placed Left, Top, and Back.
			*/
			static const GravitySpec StartBack;
			/* TODO:
			static const GravitySpec EndCenter;
			static const GravitySpec EndBack;
			static const GravitySpec CenterCenter;
			static const GravitySpec CenterBack;
			static const GravitySpec CenterStartBack;
			static const GravitySpec CenterEndBack;
			*/
			
			constexpr GravitySpec();
			constexpr GravitySpec(Gravity other);
			constexpr GravitySpec(AxisMode axisMode, LinearGravitySpec primary, LinearGravitySpec secondary, LinearGravitySpec tertiary);
			
			constexpr Gravity Compute(const Flow &flow) const;
		private:
			AxisMode AxisMode;	// NOTE: Fully unspecified always uses AxisMode physical.
			LinearGravitySpec Primary;
			LinearGravitySpec Secondary;
			LinearGravitySpec Tertiary;
	};

	inline constexpr GravitySpec::GravitySpec() :
		AxisMode(AxisMode::Physical)
	{
	}

	inline constexpr GravitySpec::GravitySpec(enum AxisMode axisMode, LinearGravitySpec primary, LinearGravitySpec secondary, LinearGravitySpec tertiary) :
		GravitySpec()
	{
		if
		(
			(primary != LinearGravitySpec::Unspecified) or
			(secondary != LinearGravitySpec::Unspecified) or
			(tertiary != LinearGravitySpec::Unspecified)
		)
		{
			AxisMode = axisMode;
			Primary = primary;
			Secondary = secondary;
			Tertiary = tertiary;
		}
	}

	inline constexpr GravitySpec GravitySpec::Unspecified;
	inline constexpr GravitySpec GravitySpec::StartCenter =
		GravitySpec(AxisMode::Logical, LinearGravitySpec::Start, LinearGravitySpec::Start, LinearGravitySpec::Center);
	inline constexpr GravitySpec GravitySpec::StartBack =
		GravitySpec(AxisMode::Logical, LinearGravitySpec::Start, LinearGravitySpec::Start, LinearGravitySpec::End);
	
	inline constexpr GravitySpec::GravitySpec(Gravity other) :
		AxisMode(AxisMode::Physical),
		Primary(other.X),
		Secondary(other.Y),
		Tertiary(other.Z)
	{
	}

	inline constexpr Gravity GravitySpec::Compute(const Flow &flow) const
	{
		switch (AxisMode)
		{
			case AxisMode::Physical:
				return
					Gravity
					{
						Primary.Compute(flow.GetHorizontalLinearDirection()),
						Secondary.Compute(flow.GetVerticalLinearDirection()),
						Tertiary.Compute(flow.GetDepthLinearDirection())
					};
			case AxisMode::Logical:
			{
				switch (flow.Orientation)
				{
					case Orientation::Horizontal:
						return
							Gravity
							{
								Primary.Compute(flow.PrimaryLinearDirection),
								Secondary.Compute(flow.SecondaryLinearDirection),
								Tertiary.Compute(flow.GetTertiaryLinearDirection())
							};
					case Orientation::Vertical:
						return
							Gravity
							{
								Secondary.Compute(flow.SecondaryLinearDirection),
								Primary.Compute(flow.PrimaryLinearDirection),
								Tertiary.Compute(flow.GetTertiaryLinearDirection())
							};
				}
			}
		}
	}
}

#endif
