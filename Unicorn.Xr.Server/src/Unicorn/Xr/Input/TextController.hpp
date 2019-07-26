#ifndef Unicorn_Xr_Input_TextController
#define Unicorn_Xr_Input_TextController

#include <bitset>
#include <Unicorn/Aux/Input/Controller.hpp>

#include "KeyboardBehavior.hpp"

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

namespace Unicorn::Xr::Input
{
	class TextController
	{
		public:
			TextController
			(
				const std::shared_ptr<Aux::Input::Controller> &keyboard,
				const std::shared_ptr<KeyboardBehavior> &behavior
			);

			void InvertLevel(uint8_t level);
			void InvertIsCapsLocked();
			void InvertIsNumLocked();

			std::shared_ptr<Widgets::TextCaret> GetCaret();
			void SetCaret(std::shared_ptr<Widgets::TextCaret> caret);
		private:
			std::shared_ptr<Aux::Input::Controller> mKeyboard;
			std::shared_ptr<KeyboardBehavior> mBehavior;
			uint8_t mLevel;
			bool mIsCapsLocked;
			bool mIsNumLocked;
			std::shared_ptr<Widgets::TextCaret> mCaret;

			void HandleKeyIsPressedChanged(Aux::Input::Component<void> key, bool oldIsPressed, bool newIsPressed);
	};
}

#endif
