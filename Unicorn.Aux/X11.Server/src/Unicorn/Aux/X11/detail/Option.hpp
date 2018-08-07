#ifndef Unicorn_Aux_X11_detail_Option
#define Unicorn_Aux_X11_detail_Option

#include <optional>
#include <variant>

namespace Unicorn::Aux::X11::detail
{
	template <typename T, typename AltEnum>
	class Option
	{
		public:
			constexpr Option();
			constexpr Option(std::nullopt_t value);
			constexpr Option(T value);
			constexpr Option(AltEnum value);

			constexpr explicit operator bool() const;

			constexpr Option &operator =(const Option &rhs) = default;
			constexpr Option &operator =(std::nullopt_t rhs);
			constexpr Option &operator =(T rhs);
			constexpr Option &operator =(AltEnum rhs);

			constexpr bool has_value() const;
			constexpr bool has_regular_value() const;
			constexpr bool has_alt_value() const;

			constexpr T regular_value() const;
			constexpr AltEnum alt_value() const;
		private:
			std::variant
			<
				std::nullopt_t,
				T,
				AltEnum
			> mValue;
	};

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum>::Option() :
		Option(std::nullopt)
	{
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum>::Option(std::nullopt_t value) :
		mValue(value)
	{
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum>::Option(T value) :
		mValue(value)
	{
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum>::Option(AltEnum value) :
		mValue(value)
	{
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum>::operator bool() const
	{
		return has_value();
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum> &Option<T, AltEnum>::operator =(std::nullopt_t rhs)
	{
		mValue = rhs;
		return *this;
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum> &Option<T, AltEnum>::operator =(T rhs)
	{
		mValue = rhs;
		return *this;
	}

	template <typename T, typename AltEnum>
	inline constexpr Option<T, AltEnum> &Option<T, AltEnum>::operator =(AltEnum rhs)
	{
		mValue = rhs;
		return *this;
	}

	template <typename T, typename AltEnum>
	inline constexpr bool Option<T, AltEnum>::has_value() const
	{
		return !std::holds_alternative<std::nullopt_t>(mValue);
	}

	template <typename T, typename AltEnum>
	inline constexpr bool Option<T, AltEnum>::has_regular_value() const
	{
		return std::holds_alternative<T>(mValue);
	}

	template <typename T, typename AltEnum>
	inline constexpr bool Option<T, AltEnum>::has_alt_value() const
	{
		return std::holds_alternative<AltEnum>(mValue);
	}

	template <typename T, typename AltEnum>
	inline constexpr T Option<T, AltEnum>::regular_value() const
	{
		return std::get<T>(mValue);
	}

	template <typename T, typename AltEnum>
	inline constexpr AltEnum Option<T, AltEnum>::alt_value() const
	{
		return std::get<AltEnum>(mValue);
	}
}

#endif
