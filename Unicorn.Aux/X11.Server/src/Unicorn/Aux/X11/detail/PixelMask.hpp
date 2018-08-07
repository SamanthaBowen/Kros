#ifndef Unicorn_Aux_X11_detail_PixelMask
#define Unicorn_Aux_X11_detail_PixelMask

#include <limits>

namespace Unicorn::Aux::X11::detail
{
	class PixelMask
	{
		public:
			static const PixelMask All;
			static const PixelMask None;

			PixelMask();
			constexpr explicit PixelMask(uint32_t value);

			constexpr explicit operator uint32_t() const;
			constexpr explicit operator uint32_t &();

			constexpr bool operator ==(const PixelMask &rhs) const;
			constexpr PixelMask operator |(PixelMask rhs) const;
			constexpr PixelMask operator &(PixelMask rhs) const;
		private:
			uint32_t mValue;
	};

	inline PixelMask::PixelMask() :
		mValue()
	{
	}

	inline constexpr PixelMask::PixelMask(uint32_t value) :
		mValue(value)
	{
	}

	constexpr PixelMask PixelMask::All { std::numeric_limits<uint32_t>::max() };
	constexpr PixelMask PixelMask::None { 0 };

	inline constexpr PixelMask::operator uint32_t() const
	{
		return mValue;
	}

	inline constexpr PixelMask::operator uint32_t &()
	{
		return mValue;
	}

	inline constexpr bool PixelMask::operator ==(const PixelMask &rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline constexpr PixelMask PixelMask::operator |(PixelMask rhs) const
	{
		return PixelMask(mValue | rhs.mValue);
	}

	inline constexpr PixelMask PixelMask::operator &(PixelMask rhs) const
	{
		return PixelMask(mValue & rhs.mValue);
	}
}

#endif
