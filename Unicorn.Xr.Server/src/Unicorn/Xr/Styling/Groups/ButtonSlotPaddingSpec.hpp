#ifndef Unicorn_Xr_Styling_Groups_ButtonSlotPaddingSpec_hpp
#define Unicorn_Xr_Styling_Groups_ButtonSlotPaddingSpec_hpp

namespace Unicorn::Xr::Styling
{
	class ButtonSlotPaddingSpec
	{
		public:
			static const ButtonSlotPaddingSpec Unspecified;

			constexpr ButtonSlotPaddingSpec();
			ButtonSlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value);
			ButtonSlotPaddingSpec(Geometry::Length x, Geometry::Length y);

			constexpr bool operator ==(const ButtonSlotPaddingSpec &rhs) const;
			constexpr bool operator !=(const ButtonSlotPaddingSpec &rhs) const;

			explicit operator boost::qvm::vec<Geometry::Length, 2>() const;

			constexpr bool GetIsDefault() const;
			constexpr bool GetIsFullySpecified() const;
			ButtonSlotPaddingSpec Cascade(const ButtonSlotPaddingSpec &upper) const;
			boost::qvm::vec<Geometry::Length, 2> Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const;
		private:
			std::optional<boost::qvm::vec<Geometry::Length, 2>> mValue;
	};

	inline constexpr ButtonSlotPaddingSpec::ButtonSlotPaddingSpec()
	{
	}

	inline constexpr const ButtonSlotPaddingSpec ButtonSlotPaddingSpec::Unspecified = ButtonSlotPaddingSpec();

	inline ButtonSlotPaddingSpec::ButtonSlotPaddingSpec(boost::qvm::vec<Geometry::Length, 2> value) :
		mValue(value)
	{
	}

	inline ButtonSlotPaddingSpec::ButtonSlotPaddingSpec(Geometry::Length x, Geometry::Length y) :
		mValue({ x, y })
	{
	}

	inline constexpr bool ButtonSlotPaddingSpec::operator ==(const ButtonSlotPaddingSpec &rhs) const
	{
		if (mValue and rhs.mValue)
		{
			return
				(X(*mValue) == X(*rhs.mValue)) and
				(Y(*mValue) == Y(*rhs.mValue));
		}
		else
			return !mValue and !rhs.mValue;
	}

	inline constexpr bool ButtonSlotPaddingSpec::operator !=(const ButtonSlotPaddingSpec &rhs) const
	{
		return !(*this == rhs);
	}

	inline ButtonSlotPaddingSpec::operator boost::qvm::vec<Geometry::Length, 2>() const
	{
		return mValue.value();
	}

	inline constexpr bool ButtonSlotPaddingSpec::GetIsDefault() const
	{
		return mValue == std::nullopt;
	}

	inline constexpr bool ButtonSlotPaddingSpec::GetIsFullySpecified() const
	{
		return mValue.has_value();
	}

	inline ButtonSlotPaddingSpec ButtonSlotPaddingSpec::Cascade(const ButtonSlotPaddingSpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline boost::qvm::vec<Geometry::Length, 2> ButtonSlotPaddingSpec::Compute(std::optional<boost::qvm::vec<Geometry::Length, 2>> parent) const
	{
		if (mValue)
			return *mValue;
		else
			return parent.value();
	}
}

#endif
