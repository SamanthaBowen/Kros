#ifndef Unicorn_Aux_X11_KeyCode_hpp
#define Unicorn_Aux_X11_KeyCode_hpp

namespace Unicorn::Aux::X11
{
	/*!
		\brief Represents an X11 ID of a physical keyboard key.
	*/
	class KeyCode
	{
		public:
			KeyCode();
			constexpr explicit KeyCode(uint8_t value);

			constexpr explicit operator uint8_t() const;
			constexpr explicit operator uint8_t &();
		private:
			uint8_t mValue;
	};

	inline KeyCode::KeyCode() :
		mValue()
	{
	}

	inline constexpr KeyCode::KeyCode(uint8_t value) :
		mValue(value)
	{
	}

	inline constexpr KeyCode::operator uint8_t() const
	{
		return mValue;
	}

	inline constexpr KeyCode::operator uint8_t &()
	{
		return mValue;
	}
}

#endif
