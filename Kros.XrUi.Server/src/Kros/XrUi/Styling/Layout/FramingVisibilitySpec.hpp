#ifndef Kros_XrUi_Styling_FramingVisibilitySpec_hpp
#define Kros_XrUi_Styling_FramingVisibilitySpec_hpp

namespace Kros::XrUi::Styling
{
	enum class FramingVisibilitySpecOption
	{
		Unspecified,
		Inherit			//!< Inherit effective value from parent.
	};

	//! \brief Represents a specification of a Widget's box frame's visibility within a Container.
	class FramingVisibilitySpec
	{
		public:
			static constexpr FramingVisibilitySpecOption Unspecified =	FramingVisibilitySpecOption::Unspecified;
			static constexpr FramingVisibilitySpecOption Inherit =		FramingVisibilitySpecOption::Inherit;

			constexpr FramingVisibilitySpec();
			constexpr FramingVisibilitySpec(bool other);
			constexpr FramingVisibilitySpec(FramingVisibilitySpecOption other);

			constexpr explicit operator bool() const;

			constexpr bool operator ==(FramingVisibilitySpec rhs) const;
			constexpr bool operator !=(FramingVisibilitySpec rhs) const;

			constexpr bool GetIsFullySpecified() const;
			constexpr FramingVisibilitySpec GetCascaded(FramingVisibilitySpec upper) const;
			constexpr void Cascade(FramingVisibilitySpec upper);
			constexpr bool Compute(std::optional<bool> parent) const;
		private:
			std::variant<bool, FramingVisibilitySpecOption> mValue;
	};

	inline constexpr FramingVisibilitySpec::FramingVisibilitySpec() :
		FramingVisibilitySpec(Unspecified)
	{
	}

	inline constexpr FramingVisibilitySpec::FramingVisibilitySpec(bool other) :
		mValue(other)
	{
	}

	inline constexpr FramingVisibilitySpec::FramingVisibilitySpec(FramingVisibilitySpecOption other) :
		mValue(other)
	{
	}

	inline constexpr FramingVisibilitySpec::operator bool() const
	{
		return std::get<bool>(mValue);
	}

	inline constexpr bool FramingVisibilitySpec::operator ==(FramingVisibilitySpec rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool FramingVisibilitySpec::operator !=(FramingVisibilitySpec rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool FramingVisibilitySpec::GetIsFullySpecified() const
	{
		return std::get_if<bool>(&mValue);
	}

	inline constexpr FramingVisibilitySpec FramingVisibilitySpec::GetCascaded(FramingVisibilitySpec upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr void FramingVisibilitySpec::Cascade(FramingVisibilitySpec upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}

	inline constexpr bool FramingVisibilitySpec::Compute(std::optional<bool> parent) const
	{
		// TODO: Use std::variant visitor instead.
		if (const auto boolean = std::get_if<bool>(&mValue))
			return *boolean;
		else if (const auto option = std::get_if<FramingVisibilitySpecOption>(&mValue))
		{
			switch (*option)
			{
				case FramingVisibilitySpec::Unspecified:
				case FramingVisibilitySpec::Inherit:
					return parent.value();
			}

			throw std::logic_error("Invalid Enum Value");
		}
		else
			throw std::bad_variant_access();
	}
}

#endif
