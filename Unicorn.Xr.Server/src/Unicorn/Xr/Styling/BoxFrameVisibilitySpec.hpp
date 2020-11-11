#ifndef Unicorn_Xr_Styling_BoxFrameVisibilityStyle_hpp
#define Unicorn_Xr_Styling_BoxFrameVisibilityStyle_hpp

namespace Unicorn::Xr::Styling
{
	enum class BoxFrameVisibilityOption
	{
		Unspecified,
		Inherit			//!< Inherit effective value from parent.
	};

	/*!
		\return Represents a specification of a Widget's box frame's visibility within a Container.
	*/
	class BoxFrameVisibilitySpec
	{
		public:
			static constexpr BoxFrameVisibilityOption Unspecified = BoxFrameVisibilityOption::Unspecified;
			static constexpr BoxFrameVisibilityOption Inherit = BoxFrameVisibilityOption::Inherit;

			constexpr BoxFrameVisibilitySpec();
			constexpr BoxFrameVisibilitySpec(BoxFrameVisibilityOption other);
			constexpr BoxFrameVisibilitySpec(bool other);

			constexpr explicit operator bool() const;

			constexpr bool operator ==(const BoxFrameVisibilitySpec &rhs) const;
			constexpr bool operator !=(const BoxFrameVisibilitySpec &rhs) const;

			constexpr bool GetIsFullySpecified() const;
			constexpr BoxFrameVisibilitySpec Cascade(BoxFrameVisibilitySpec upper) const;
			constexpr bool Compute(std::optional<bool> parent) const;
		private:
			std::variant
			<
				BoxFrameVisibilityOption,
				bool
			> mValue;
	};

	inline constexpr BoxFrameVisibilitySpec::BoxFrameVisibilitySpec() :
		BoxFrameVisibilitySpec(BoxFrameVisibilityOption::Unspecified)
	{
	}

	inline constexpr BoxFrameVisibilitySpec::BoxFrameVisibilitySpec(BoxFrameVisibilityOption other) :
		mValue(other)
	{
	}

	inline constexpr BoxFrameVisibilitySpec::BoxFrameVisibilitySpec(bool other) :
		mValue(other)
	{
	}

	inline constexpr BoxFrameVisibilitySpec::operator bool() const
	{
		return std::get<bool>(mValue);
	}

	inline constexpr bool BoxFrameVisibilitySpec::operator ==(const BoxFrameVisibilitySpec &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool BoxFrameVisibilitySpec::operator !=(const BoxFrameVisibilitySpec &rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool BoxFrameVisibilitySpec::GetIsFullySpecified() const
	{
		return std::get_if<bool>(&mValue);
	}

	inline constexpr BoxFrameVisibilitySpec BoxFrameVisibilitySpec::Cascade(BoxFrameVisibilitySpec upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr bool BoxFrameVisibilitySpec::Compute(std::optional<bool> parent) const
	{
		if (const auto option = std::get_if<BoxFrameVisibilityOption>(&mValue))
		{
			switch (*option)
			{
				case BoxFrameVisibilitySpec::Unspecified:
					return parent.value();
				case BoxFrameVisibilitySpec::Inherit:
					return parent.value();
			}
		}
		else if (const auto boolean = std::get_if<bool>(&mValue))
			return *boolean;
		else
			throw std::bad_variant_access();
	}
}

#endif
