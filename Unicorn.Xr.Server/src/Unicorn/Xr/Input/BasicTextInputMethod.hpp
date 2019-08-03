#ifndef Unicorn_Xr_Input_BasicTextInputMethod
#define Unicorn_Xr_Input_BasicTextInputMethod

#include <bitset>

#include <Unicorn/Aux/Clipboards/Clipboard.hpp>
#include <Unicorn/Aux/Input/Controller.hpp>
#include <Unicorn/Aux/Input/InputMethod.hpp>

#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "CaretOperation.hpp"

namespace Unicorn::Xr::Input
{
	class KeyboardBehavior;
	class KeyLevelCustomModifierBehavior;

	class BasicTextInputMethod :
		public Aux::Input::InputMethod
	{
		public:
			class Context
			{
				friend BasicTextInputMethod;

				public:
					Context(const Context &) = delete;
					Context(Context &&) = delete;

					std::shared_ptr<const Widgets::TextCaret> GetCaret() const;
					Aux::Clipboards::Clipboard &GetClipboard();

					void CaretMove(Utils::Text::any_text_iterator textPosition);
					void CaretInsert(Utils::Text::utf8_view obj);
					void CaretErase(Utils::Text::any_text_iterator textPosition);
					void CaretStartSelection();
					void CaretStopSelection();

					void InvertLevel(uint8_t level);
					void InvertIsCapsLocked();
					void InvertIsNumLocked();
					void SetCustomModifier(const KeyLevelCustomModifierBehavior *modifier);
				private:
					BasicTextInputMethod *mOwner;

					Context(BasicTextInputMethod *owner);
			};

			BasicTextInputMethod
			(
				std::shared_ptr<Aux::Input::Controller> keyboard,
				std::shared_ptr<const KeyboardBehavior> behavior
			);
		private:
			std::shared_ptr<const Widgets::TextCaret> GetCaret();
			void SetCaret(std::shared_ptr<const Widgets::TextCaret> caret);

			std::shared_ptr<Aux::Input::Controller> mKeyboard;
			std::shared_ptr<const KeyboardBehavior> mBehavior;

			Aux::Clipboards::Clipboard mClipboard;

			const KeyLevelCustomModifierBehavior *mCustomModifer;
			uint8_t mLevel;
			bool mIsCapsLocked;
			bool mIsNumLocked;

			std::shared_ptr<const Widgets::TextCaret> mCaret;

			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text_iterator>> *mCaretMove;
			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text>> *mCaretInsert;
			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text_iterator>> *mCaretErase;
			Aux::Input::OutSignal<CaretOperation<void>> *mCaretStartSelection;
			Aux::Input::OutSignal<CaretOperation<void>> *mCaretStopSelection;
			boost::signals2::scoped_connection mPrimaryCaretCreatedConnection;

			void CaretMove(Utils::Text::any_text_iterator textPosition);
			void CaretInsert(Utils::Text::utf8_view obj);
			void CaretErase(Utils::Text::any_text_iterator textPosition);
			void CaretStartSelection();
			void CaretStopSelection();

			void InvertLevel(uint8_t level);
			void InvertIsCapsLocked();
			void InvertIsNumLocked();

			void HandleKeyIsPressedChanged(Aux::Input::Component<void> key, bool oldIsPressed, bool newIsPressed);
	};
}

#endif
