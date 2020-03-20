#ifndef Unicorn_Xr_Styling_Gravity_hpp
#define Unicorn_Xr_Styling_Gravity_hpp

#include "Flow.hpp"
#include "LinearGravity.hpp"

namespace Unicorn::Xr::Styling
{
	//! \brief A vector by which to align content.
	class Gravity
	{
		public:
			static const Gravity CenterCenter;
			static const Gravity CenterBack;

			LinearGravity X;
			LinearGravity Y;
			LinearGravity Z;

			constexpr Gravity(LinearGravity x, LinearGravity y, LinearGravity z);
			constexpr Gravity(Axis axis, LinearGravity linearGravity);
			boost::qvm::vec<double, 3> GetVector() const;
	};
	
	enum class AxisMode
	{
		Physical,	//!< Always use X as Primary, Y as Secondary, Z as Tertiary.
		Logical,
	};
	
	class GravitySpec
	{
		public:
			static const GravitySpec Unspecified;
			/* TODO:
			static const Alignment TextStartCenter;
			static const Alignment TextStartBack;
			static const Alignment TextEndCenter;
			static const Alignment TextEndBack;
			static const Alignment CenterCenter;
			static const Alignment CenterBack;
			static const Alignment CenterStartBack;
			static const Alignment CenterEndBack;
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
	
	constexpr Gravity::Gravity(LinearGravity x, LinearGravity y, LinearGravity z) :
		X(x), Y(y), Z(z)
	{
	}

	inline constexpr Gravity::Gravity(Axis axis, LinearGravity linearGravity) :
		X(axis == Axis::X ? linearGravity : LinearGravity::Center),
		Y(axis == Axis::Y ? linearGravity : LinearGravity::Center),
		Z(axis == Axis::Z ? linearGravity : LinearGravity::Center)
	{
	}
	
	inline boost::qvm::vec<double, 3> Gravity::GetVector() const
	{
		return
			boost::qvm::vec<double, 3> { double(X), double(Y), double(Z) };
	}
	
	inline constexpr GravitySpec::GravitySpec() :
		AxisMode(AxisMode::Physical)
	{
	}
	
	inline constexpr GravitySpec GravitySpec::Unspecified;
	
	inline constexpr GravitySpec::GravitySpec(Gravity other) :
		AxisMode(AxisMode::Physical),
		Primary(other.X),
		Secondary(other.Y),
		Tertiary(other.Z)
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
