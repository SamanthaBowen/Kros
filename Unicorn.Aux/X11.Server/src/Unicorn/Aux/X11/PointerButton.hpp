#ifndef Unicorn_Aux_X11_PointerButton_hpp
#define Unicorn_Aux_X11_PointerButton_hpp

namespace Unicorn::Aux::X11
{
	class PointerButton
	{
		public:
			// TODO: Document
			static const PointerButton PrimaryButton;		// Left Button for Right-Handed People
			static const PointerButton SecondaryButton;	// Right Button for Right-Handed People
			static const PointerButton MiddleButton;		// Middle Button

			constexpr explicit PointerButton(uint8_t value);

			constexpr explicit operator uint8_t() const;
			constexpr explicit operator uint8_t &();
		private:
			uint8_t mValue;
	};

	inline constexpr PointerButton::PointerButton(uint8_t value) :
		mValue(value)
	{
	}

	inline constexpr PointerButton PointerButton::PrimaryButton { 1 };
	inline constexpr PointerButton PointerButton::MiddleButton { 2 };
	inline constexpr PointerButton PointerButton::SecondaryButton { 3 };

	inline constexpr PointerButton::operator uint8_t() const
	{
		return mValue;
	}

	inline constexpr PointerButton::operator uint8_t &()
	{
		return mValue;
	}
}

#endif
