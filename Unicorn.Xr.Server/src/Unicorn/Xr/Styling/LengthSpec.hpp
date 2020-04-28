#ifndef LengthSpec_hpp
#define LengthSpec_hpp

#include "Unicorn/Xr/Geometry/Quantities.hpp"

namespace Unicorn::Xr::Styling
{
	class LengthSpec
	{
		public:
			static const LengthSpec Unspecified;
			// TODO: Inherit

			constexpr LengthSpec();
			constexpr LengthSpec(Geometry::Length value);

			constexpr bool operator ==(LengthSpec rhs) const;
			constexpr bool operator !=(LengthSpec rhs) const;

			constexpr explicit operator Geometry::Length() const;

			constexpr bool GetIsDefault() const;
			constexpr bool GetIsFullySpecified() const;
			constexpr LengthSpec Cascade(const LengthSpec &upper) const;
			constexpr Geometry::Length Compute(std::optional<Geometry::Length> parent) const;
		private:
			std::optional<Geometry::Length> mValue;
	};

	inline constexpr LengthSpec::LengthSpec()
	{
	}

	constexpr const LengthSpec LengthSpec::Unspecified = LengthSpec();

	inline constexpr LengthSpec::LengthSpec(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr bool LengthSpec::operator ==(LengthSpec rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool LengthSpec::operator !=(LengthSpec rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr LengthSpec::operator Geometry::Length() const
	{
		return mValue.value();
	}

	inline constexpr bool LengthSpec::GetIsDefault() const
	{
		return *this == Unspecified;
	}

	inline constexpr bool LengthSpec::GetIsFullySpecified() const
	{
		return mValue.has_value();
	}

	inline constexpr LengthSpec LengthSpec::Cascade(const LengthSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr Geometry::Length LengthSpec::Compute(std::optional<Geometry::Length> parent) const
	{
		if (*this == Unspecified)
			return parent.value();
		else
			return *mValue;
	}
}

#endif
