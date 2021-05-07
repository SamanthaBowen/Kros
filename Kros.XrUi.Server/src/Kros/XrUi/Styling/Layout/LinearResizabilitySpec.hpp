#ifndef Kros_XrUi_Styling_Layout_LinearResizabilitySpec_hpp
#define Kros_XrUi_Styling_Layout_LinearResizabilitySpec_hpp

#include <variant>

namespace Kros::XrUi::Styling
{
	enum class LinearResizabilitySpecOption
	{
		Unspecified	= 0,
		Inherit		= 1,
	};

	class LinearResizabilitySpec
	{
		public:
			static constexpr const LinearResizabilitySpecOption Unspecified = LinearResizabilitySpecOption::Unspecified;
			static constexpr const LinearResizabilitySpecOption Inherit = LinearResizabilitySpecOption::Inherit;

			constexpr LinearResizabilitySpec();
			constexpr LinearResizabilitySpec(LinearResizabilitySpecOption value);
			constexpr LinearResizabilitySpec(bool value);

			constexpr explicit operator bool() const;

			constexpr bool operator ==(LinearResizabilitySpec rhs) const;
			constexpr bool operator !=(LinearResizabilitySpec rhs) const;

			constexpr bool GetIsFullySpecified() const;
			constexpr LinearResizabilitySpec GetCascaded(const LinearResizabilitySpec &upper) const;
			constexpr void Cascade(const LinearResizabilitySpec &upper);
			constexpr bool Compute(const bool *parent) const;
		private:
			enum class Option
			{
				Unspecified	= std::underlying_type_t<Option>(LinearResizabilitySpecOption::Unspecified),
				Inherit		= std::underlying_type_t<Option>(LinearResizabilitySpecOption::Inherit),
				False,
				True,
			};

			Option mValue;
	};

	inline constexpr LinearResizabilitySpec::LinearResizabilitySpec() :
		LinearResizabilitySpec(Unspecified)
	{
	}

	inline constexpr LinearResizabilitySpec::LinearResizabilitySpec(LinearResizabilitySpecOption value) :
		mValue(Option(value))
	{
	}

	inline constexpr LinearResizabilitySpec::LinearResizabilitySpec(bool value) :
		mValue(value ? Option::True : Option::False)
	{
	}

	inline constexpr LinearResizabilitySpec::operator bool() const
	{
		switch (mValue)
		{
			case Option::False:
				return false;
			case Option::True:
				return true;
			default:
				throw std::logic_error("Specified linear resizability is not a boolean value.");
		}
	}

	inline constexpr bool LinearResizabilitySpec::operator ==(LinearResizabilitySpec rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr bool LinearResizabilitySpec::operator !=(LinearResizabilitySpec rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline constexpr bool LinearResizabilitySpec::GetIsFullySpecified() const
	{
		switch (mValue)
		{
			case Option::Unspecified:
			case Option::Inherit:
				return false;
			case Option::False:
			case Option::True:
				return true;
		}

		throw std::bad_variant_access();
	}

	inline constexpr LinearResizabilitySpec LinearResizabilitySpec::GetCascaded(const LinearResizabilitySpec &upper) const
	{
		if (*this == Unspecified)
			return upper;
		else
			return *this;
	}

	inline constexpr void LinearResizabilitySpec::Cascade(const LinearResizabilitySpec &upper)
	{
		if (*this == Unspecified)
			*this = upper;
	}

	inline constexpr bool LinearResizabilitySpec::Compute(const bool *parent) const
	{
		switch (mValue)
		{
			case Option::Unspecified:
			case Option::Inherit:
				return parent ? *parent : false;
			case Option::False:
				return false;
			case Option::True:
				return true;
		}

		throw std::logic_error("Invalid Enum Value");
	}
}

#endif
