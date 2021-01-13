#ifndef Unicorn_Xr_Styling_LinearGravity_hpp
#define Unicorn_Xr_Styling_LinearGravity_hpp

#include <variant>

#include "LinearDirection.hpp"

namespace Unicorn::Xr::Styling
{
	//! \brief The position to align along a given axis.
	enum class LinearGravity :
		int8_t
	{
		Negative = -1,	//!< At the negative end.
		Center = 0,		//!< At the center.
		Positive = 1,	//!< At the positive end.
	};

	enum class LogicalLinearGravity :
		int8_t
	{
		Start = -1,		//!< At the start.
		Center = 0,		//!< At the center.
		End = 1,		//!< At the end.
	};

	class LinearGravitySpec
	{
		public:
			static const LinearGravitySpec			Unspecified;
			static constexpr LinearGravity			Negative	= LinearGravity::Negative;
			static constexpr LinearGravity			Center		= LinearGravity::Center;
			static constexpr LinearGravity			Positive	= LinearGravity::Positive;
			static constexpr LogicalLinearGravity	Start		= LogicalLinearGravity::Start;
			static constexpr LogicalLinearGravity	End			= LogicalLinearGravity::End;
			
			constexpr LinearGravitySpec() = default;
			constexpr LinearGravitySpec(LinearGravity other);
			constexpr LinearGravitySpec(LogicalLinearGravity other);
			
			constexpr explicit operator LinearGravity() const;
			
			constexpr bool operator ==(const LinearGravitySpec &rhs) const;
			constexpr bool operator !=(const LinearGravitySpec &rhs) const;
			
			constexpr LinearGravity Compute(LinearDirection baseDirection) const;
		private:
			std::variant
			<
				std::monostate,
				LinearGravity,
				LogicalLinearGravity
			>
			mValue;
	};

	inline constexpr const LinearGravitySpec LinearGravitySpec::Unspecified;

	inline constexpr LinearGravitySpec::LinearGravitySpec(LinearGravity other) :
		mValue(other)
	{
	}

	inline constexpr LinearGravitySpec::LinearGravitySpec(LogicalLinearGravity other)
	{
		if (other == LogicalLinearGravity::Center)
			mValue = decltype(mValue)(LinearGravity::Center);
		else
			mValue = decltype(mValue)(other);
	}

	inline constexpr LinearGravitySpec::operator LinearGravity() const
	{
		return std::get<LinearGravity>(mValue);
	}

	inline constexpr bool LinearGravitySpec::operator ==(const LinearGravitySpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool LinearGravitySpec::operator !=(const LinearGravitySpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr LinearGravity LinearGravitySpec::Compute(LinearDirection baseDirection) const
	{
		if (std::holds_alternative<std::monostate>(mValue))
			return LinearGravitySpec(Start).Compute(baseDirection);
		else if (const auto physical = std::get_if<LinearGravity>(&mValue))
			return *physical;
		else if (const auto logical = std::get_if<LogicalLinearGravity>(&mValue))
		{
			switch (*logical)
			{
				case LogicalLinearGravity::Start:
					return LinearGravity(-int8_t(baseDirection));
				case LogicalLinearGravity::Center:
					return LinearGravity::Center;
				case LogicalLinearGravity::End:
					return LinearGravity(int8_t(baseDirection));
			}
		}
		else
			throw std::bad_variant_access();
	}
}

#endif
