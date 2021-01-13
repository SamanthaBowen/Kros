#ifndef Unicorn_Aux_X11_detail_Timestamp
#define Unicorn_Aux_X11_detail_Timestamp

namespace Unicorn::Aux::X11::detail
{
	class Timestamp
	{
		public:
			static const Timestamp CurrentTimeOption;

			Timestamp();
			constexpr explicit Timestamp(uint32_t value);

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(const Timestamp &rhs) const;
		private:
			uint32_t mValue;
	};

	inline Timestamp::Timestamp() :
		mValue()
	{
	}

	inline constexpr Timestamp::Timestamp(uint32_t value) :
		mValue(value)
	{
	}

	constexpr Timestamp Timestamp::CurrentTimeOption = Timestamp(0);

	inline constexpr Timestamp::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr Timestamp::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool Timestamp::operator ==(const Timestamp &rhs) const
	{
		return mValue == rhs.mValue;
	}
}

#endif
