#ifndef Unicorn_Xr_Input_TextController
#define Unicorn_Xr_Input_TextController

#include <bitset>

#include "VirtualKeyboard.hpp"
#include "KeyboardBehavior.hpp"

#include "Unicorn/Xr/Widgets/TextCaret.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	class TextController
	{
		public:
			TextController
			(
				const std::shared_ptr<VirtualKeyboard> &keyboard,
				const std::shared_ptr<KeyboardBehavior> &behavior
			);

			void InvertLevel(uint8_t level);
			void InvertIsCapsLocked();
			void InvertIsNumLocked();

			std::shared_ptr<Widgets::TextCaret> GetCaret();
			void SetCaret(const std::shared_ptr<Widgets::TextCaret> &caret);
		private:
			std::shared_ptr<VirtualKeyboard> mKeyboard;
			std::shared_ptr<KeyboardBehavior> mBehavior;
			uint8_t mLevel;
			bool mIsCapsLocked;
			bool mIsNumLocked;
			std::shared_ptr<Widgets::TextCaret> mCaret;

			void HandleKeyIsPressedChanged(KeySymbol keySymbol, bool oldIsPressed, bool newIsPressed);
	};
}
}
}

#endif
