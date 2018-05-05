#ifndef Unicorn_Aux_X11_KeyCode_hpp
#define Unicorn_Aux_X11_KeyCode_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class KeyCode
	{
		public:
			constexpr explicit KeyCode(uint8_t value);

			constexpr explicit operator uint8_t() const;
			constexpr explicit operator uint8_t &();
		private:
			uint8_t mValue;
	};

	inline constexpr explicit KeyCode::KeyCode(uint8_t value) :
		mValue(value)
	{
	}

	inline constexpr explicit KeyCode::operator uint8_t() const
	{
		return mValue;
	}

	inline constexpr explicit KeyCode::operator uint8_t &()
	{
		return mValue;
	}
}
}
}

#endif
