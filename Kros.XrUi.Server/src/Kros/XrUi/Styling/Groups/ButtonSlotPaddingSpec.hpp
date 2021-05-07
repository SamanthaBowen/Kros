#ifndef Kros_XrUi_Styling_Groups_ButtonSlotPaddingSpec_hpp
#define Kros_XrUi_Styling_Groups_ButtonSlotPaddingSpec_hpp

#include <boost/qvm/vec_access.hpp>

#include "../LengthSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct ButtonSlotPaddingSpec
	{
		static const LengthSpecOption Unspecified = LengthSpecOption::Unspecified;
		static const LengthSpecOption Inherit = LengthSpecOption::Inherit;

		LengthSpec X;
		LengthSpec Y;

		constexpr ButtonSlotPaddingSpec();
		ButtonSlotPaddingSpec(const ButtonSlotPaddingSpec &rhs) = default;
		constexpr ButtonSlotPaddingSpec(LengthSpecOption value);
		ButtonSlotPaddingSpec(LengthSpec x, LengthSpec y);
		ButtonSlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value);

		constexpr bool operator ==(const ButtonSlotPaddingSpec &rhs) const;
		constexpr bool operator !=(const ButtonSlotPaddingSpec &rhs) const;

		explicit operator boost::qvm::vec<Geometry::Length, 2>() const;

		constexpr bool GetIsDefault() const;
		constexpr bool GetIsFullySpecified() const;
		ButtonSlotPaddingSpec GetCascaded(const ButtonSlotPaddingSpec &upper) const;
		void Cascade(const ButtonSlotPaddingSpec &upper);
		boost::qvm::vec<Geometry::Length, 2> Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const;
	};

	inline constexpr ButtonSlotPaddingSpec::ButtonSlotPaddingSpec()
	{
	}

	inline constexpr ButtonSlotPaddingSpec::ButtonSlotPaddingSpec(LengthSpecOption value) :
		X(value),
		Y(value)
	{
	}

	inline ButtonSlotPaddingSpec::ButtonSlotPaddingSpec(LengthSpec x, LengthSpec y) :
		X(x),
		Y(y)
	{
	}

	inline ButtonSlotPaddingSpec::ButtonSlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value) :
		X(boost::qvm::X(value)),
		Y(boost::qvm::Y(value))
	{
	}

	inline constexpr bool ButtonSlotPaddingSpec::operator ==(const ButtonSlotPaddingSpec &rhs) const
	{
		return
			(X == rhs.X) and
			(Y == rhs.Y);
	}

	inline constexpr bool ButtonSlotPaddingSpec::operator !=(const ButtonSlotPaddingSpec &rhs) const
	{
		return !(*this == rhs);
	}

	inline ButtonSlotPaddingSpec::operator boost::qvm::vec<Geometry::Length, 2>() const
	{
		return { Geometry::Length(X), Geometry::Length(Y) };
	}

	inline constexpr bool ButtonSlotPaddingSpec::GetIsDefault() const
	{
		return *this == Unspecified;
	}

	inline constexpr bool ButtonSlotPaddingSpec::GetIsFullySpecified() const
	{
		return
			X.GetIsFullySpecified() and
			Y.GetIsFullySpecified();
	}

	inline ButtonSlotPaddingSpec ButtonSlotPaddingSpec::GetCascaded(const ButtonSlotPaddingSpec &upper) const
	{
		return { X.GetCascaded(upper.X), Y.GetCascaded(upper.Y) };
	}

	inline void ButtonSlotPaddingSpec::Cascade(const ButtonSlotPaddingSpec &upper)
	{
		X.Cascade(upper.X);
		Y.Cascade(upper.Y);
	}

	inline boost::qvm::vec<Geometry::Length, 2> ButtonSlotPaddingSpec::Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const
	{
		if (parent)
			return { X.Compute(boost::qvm::X(*parent)), Y.Compute(boost::qvm::Y(*parent)) };
		else
			return { X.Compute(std::nullopt), Y.Compute(std::nullopt) };
	}
}

#endif
