/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_XrUi_Input_BasicTextInputMethod
#define Kros_XrUi_Input_BasicTextInputMethod

#include <bitset>
#include <chrono>

#include <Kros/Aux/Clipboards/Clipboard.hpp>
#include <Kros/Aux/Input/Controller.hpp>
#include <Kros/Aux/Input/InputMethod.hpp>

#include "Kros/XrUi/TextCaret.hpp"
#include "CaretOperation.hpp"

namespace Kros::XrUi::Input
{
	class KeyboardBehavior;
	class NormalKeyBehavior;
	class CustomModifierKeyBehavior;

	//! \brief Input Method for text input.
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

					std::shared_ptr<const TextCaret> GetCaret() const;
					Aux::Clipboards::Clipboard &GetClipboard();

					void CaretMove(Utils::Text::any_text_iterator textPosition);
					void CaretInsert(Utils::Text::utf8_view obj);
					void CaretErase(Utils::Text::any_text_iterator textPosition);
					void CaretStartSelection();
					void CaretStopSelection();

					uint8_t GetLevel() const;
					void AddLevelSet(uint8_t level);
					void RemoveLevelSet(uint8_t level);
					void UnstickyModifiers();

					void SetKeyHold(const NormalKeyBehavior *behavior);

					bool GetIsCapsLocked() const;
					void InvertIsCapsLocked();
					bool GetIsNumLocked() const;
					void InvertIsNumLocked();
					void SetCustomModifier(const CustomModifierKeyBehavior *modifier);
				private:
					BasicTextInputMethod *mOwner;

					Context(BasicTextInputMethod *owner);
			};

			BasicTextInputMethod
			(
				std::shared_ptr<Aux::Input::Controller> keyboard,
				std::shared_ptr<const KeyboardBehavior> behavior
			);

			/*!
				\brief Get the current level.

				When no modifiers are applied, the level is 0.
				When only the Shift modifier is applied, the level is 1.
				Other modifier keys such as AltGr can affect the level.
			*/
			uint8_t GetLevel() const;

			bool GetIsCapsLocked() const;
			bool GetIsNumLocked() const;

			//! \brief Get whether level modifiers remain active after release until a normal key is pressed.
			bool GetLevelsSticky() const;

			//! \brief Set whether level modifiers remain active after release until a normal key is pressed.
			void SetLevelsSticky(bool levelsSticky);

			//! \brief Get the delay before a continued key press is considered a hold.
			std::chrono::steady_clock::duration GetKeyHoldDelay() const;

			//! \brief Set the delay before a continued key press is considered a hold.
			void SetKeyHoldDelay(std::chrono::steady_clock::duration keyHoldDelay);

			// TODO: Get and Set KeyHoldRepeatFrequency
		private:
			std::shared_ptr<const TextCaret> GetCaret();
			void SetCaret(std::shared_ptr<const TextCaret> caret);

			std::shared_ptr<Aux::Input::Controller> mKeyboard;
			std::shared_ptr<const KeyboardBehavior> mBehavior;

			bool mLevelsSticky;
			std::chrono::steady_clock::duration mKeyHoldDelay;
			std::chrono::steady_clock::duration mKeyHoldRepeatPeriod;

			Aux::Clipboards::Clipboard mClipboard;

			const CustomModifierKeyBehavior *mCustomModifier;
			std::vector<uint8_t> mCountByLevelShift;
			std::vector<uint8_t> mCountByLevelShiftSticky;
			uint8_t mLevel;
			bool mIsCapsLocked;
			bool mIsNumLocked;

			const NormalKeyBehavior *mKeyHoldBehavior;
			std::chrono::steady_clock::time_point mKeyHoldStart;
			std::chrono::steady_clock::time_point mKeyHoldNextRepeat;

			std::shared_ptr<const TextCaret> mCaret;
			boost::signals2::scoped_connection mCaretRemovedConnection;

			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text_iterator>> *mCaretMove;
			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text>> *mCaretInsert;
			Aux::Input::OutSignal<CaretOperation<Utils::Text::any_text_iterator>> *mCaretErase;
			Aux::Input::OutSignal<CaretOperation<void>> *mCaretStartSelection;
			Aux::Input::OutSignal<CaretOperation<void>> *mCaretStopSelection;
			boost::signals2::scoped_connection mPrimaryCaretCreatedConnection;

			std::function<void ()> mUiTickHandler;

			void CaretMove(Utils::Text::any_text_iterator textPosition);
			void CaretInsert(Utils::Text::utf8_view obj);
			void CaretErase(Utils::Text::any_text_iterator textPosition);
			void CaretStartSelection();
			void CaretStopSelection();

			void InvertLevel(uint8_t level);
			void InvertIsCapsLocked();
			void InvertIsNumLocked();
			void UnstickyModifiers();

			void UpdateKeyboardOutputs();
			void ResetKeyboardOutputs();

			void HandleKeyIsClickedChanged(Aux::Input::Component<void> key, bool oldIsPressed, bool newIsPressed);
			void HandleUiTick();
	};
}

#endif
