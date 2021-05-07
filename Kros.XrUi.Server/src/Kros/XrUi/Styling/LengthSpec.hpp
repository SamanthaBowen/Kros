#ifndef Kros_XrUi_Styling_LengthSpec_hpp
#define Kros_XrUi_Styling_LengthSpec_hpp

#include <variant>
#include "Kros/XrUi/Geometry/Quantities.hpp"

namespace Kros::XrUi
{
	enum class LengthSpecOption
	{
		Unspecified,
		Inherit,
	};

	class LengthSpec
	{
		public:
			static constexpr const LengthSpecOption Unspecified = LengthSpecOption::Unspecified;
			static constexpr const LengthSpecOption Inherit = LengthSpecOption::Inherit;

			constexpr LengthSpec();
			constexpr LengthSpec(const LengthSpec &other);
			constexpr LengthSpec(Geometry::Length value);
			constexpr LengthSpec(LengthSpecOption value);

			constexpr bool operator ==(LengthSpec rhs) const;
			constexpr bool operator !=(LengthSpec rhs) const;

			constexpr explicit operator Geometry::Length() const;

			constexpr bool GetIsFullySpecified() const;
			constexpr LengthSpec GetCascaded(LengthSpec upper) const;
			constexpr void Cascade(LengthSpec upper);
			constexpr Geometry::Length Compute(std::optional<Geometry::Length> parent) const;
		private:
			std::variant<Geometry::Length, LengthSpecOption> mValue;
	};

	inline constexpr LengthSpec::LengthSpec() :
		LengthSpec(Unspecified)
	{
	}

	// HACK: Use variant copy constructor if compiler recognizes it as constexpr.
	inline constexpr LengthSpec::LengthSpec(const LengthSpec &other)// :
		//mValue(other.mValue)
	{
		mValue = other.mValue;
	}

	inline constexpr LengthSpec::LengthSpec(Geometry::Length value) :
		mValue(value)
	{
	}

	inline constexpr LengthSpec::LengthSpec(LengthSpecOption value) :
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
		return std::get<Geometry::Length>(mValue);
	}

	inline constexpr bool LengthSpec::GetIsFullySpecified() const
	{
		return std::get_if<Geometry::Length>(&mValue);
	}

	inline constexpr LengthSpec LengthSpec::GetCascaded(LengthSpec upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr void LengthSpec::Cascade(LengthSpec upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}

	inline constexpr Geometry::Length LengthSpec::Compute(std::optional<Geometry::Length> parent) const
	{
		if (const auto *option = std::get_if<LengthSpecOption>(&mValue))
		{
			switch (*option)
			{
				case Unspecified:
				case Inherit:
					if (parent)
						return *parent;
					else
						throw std::invalid_argument("Can not inherit when no parent is given.");
			}

			throw std::logic_error("Invalid Enum Value");
		}
		else if (const auto *length = std::get_if<Geometry::Length>(&mValue))
			return *length;
		else
			throw std::bad_variant_access();
	}
}

#endif
