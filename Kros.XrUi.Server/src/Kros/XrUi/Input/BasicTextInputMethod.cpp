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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "BasicTextInputMethod.hpp"

#include <functional>
#include <Kros/Aux/Input/Access.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>

#include "Kros/XrUi/XrUiSession.hpp"

#include "KeyboardBehavior.hpp"
#include "Actions/Text.hpp"
#include "Components/Virtual.hpp"

using namespace std;
using namespace std::chrono;
using namespace std::chrono_literals;
using namespace std::placeholders;

using namespace Kros::Utils;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Clipboards;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Components;
using namespace Kros::XrUi::Widgets;

BasicTextInputMethod::Context::Context(BasicTextInputMethod *owner) :
	mOwner(owner)
{
}

shared_ptr<const TextCaret> BasicTextInputMethod::Context::GetCaret() const
{
	return mOwner->GetCaret();
}

Clipboard &BasicTextInputMethod::Context::GetClipboard()
{
	return mOwner->mClipboard;
}

void BasicTextInputMethod::Context::CaretMove(any_text_iterator textPosition)
{
	mOwner->CaretMove(move(textPosition));
}

void BasicTextInputMethod::Context::CaretInsert(utf8_view obj) { mOwner->CaretInsert(obj); }

void BasicTextInputMethod::Context::CaretErase(any_text_iterator textPosition)
{
	mOwner->CaretErase(move(textPosition));
}

void BasicTextInputMethod::Context::CaretStartSelection() { mOwner->CaretStartSelection(); }
void BasicTextInputMethod::Context::CaretStopSelection() { mOwner->CaretStopSelection(); }

uint8_t BasicTextInputMethod::Context::GetLevel() const { return mOwner->GetLevel(); }

void BasicTextInputMethod::Context::AddLevelSet(uint8_t level)
{
	auto &countByLevelShiftSticky = mOwner->mCountByLevelShiftSticky;
	auto &countByLevelShift = mOwner->mCountByLevelShift;

	for (uint8_t levelShift = 0; (level >> levelShift) != 0; ++levelShift)
	{
		if (level & (1 << levelShift))
		{
			if (countByLevelShift.size() <= levelShift)
			{
				countByLevelShift.resize(levelShift + 1, 0);
				countByLevelShiftSticky.resize(levelShift + 1, 0);
			}

			if (mOwner->mLevelsSticky)
				++countByLevelShiftSticky[levelShift];

			if (countByLevelShift[levelShift]++ == 0)
				mOwner->InvertLevel(1 << levelShift);
		}
	}
}

void BasicTextInputMethod::Context::RemoveLevelSet(uint8_t level)
{
	const auto &countByLevelShiftSticky = mOwner->mCountByLevelShiftSticky;
	auto &countByLevelShift = mOwner->mCountByLevelShift;

	for (uint8_t levelShift = 0; (level >> levelShift) != 0; ++levelShift)
	{
		if (level & (1 << levelShift))
		{
			if (--countByLevelShift[levelShift] == 0)
			{
				if (!countByLevelShiftSticky[levelShift])
					mOwner->InvertLevel(1 << levelShift);
			}
		}
	}
}

void BasicTextInputMethod::Context::UnstickyModifiers()
{
	mOwner->UnstickyModifiers();
}

void BasicTextInputMethod::Context::SetKeyHold(const NormalKeyBehavior *behavior)
{
	mOwner->mKeyHoldBehavior = behavior;

	if (mOwner->mKeyHoldBehavior)
		mOwner->mKeyHoldNextRepeat = steady_clock::now() + mOwner->mKeyHoldDelay;
}

bool BasicTextInputMethod::Context::GetIsCapsLocked() const { return mOwner->GetIsCapsLocked(); }
void BasicTextInputMethod::Context::InvertIsCapsLocked() { mOwner->InvertIsCapsLocked(); }

bool BasicTextInputMethod::Context::GetIsNumLocked() const { return mOwner->GetIsNumLocked(); }
void BasicTextInputMethod::Context::InvertIsNumLocked() { mOwner->InvertIsNumLocked(); }

void BasicTextInputMethod::Context::SetCustomModifier(const CustomModifierKeyBehavior *modifier)
{
	mOwner->mCustomModifier = modifier;
}

BasicTextInputMethod::BasicTextInputMethod
(
	shared_ptr<Controller> keyboard,
	shared_ptr<const KeyboardBehavior> behavior
) :
	InputMethod
	(
		InputMethod::InputMethodBuilder()
			.AddField(Actions::Text::PrimaryCaretCreated)
			.AddField(Actions::Text::Caret::Remove)
			.AddField(Actions::Text::Caret::Move)
			.AddField(Actions::Text::Caret::Insert)
			.AddField(Actions::Text::Caret::Erase)
			.AddField(Actions::Text::Caret::StartSelection)
			.AddField(Actions::Text::Caret::StopSelection)
	),
	mKeyboard(move(keyboard)),
	mBehavior(move(behavior)),
	mCustomModifier(nullptr),
	mLevel(0),
	mIsCapsLocked(false),
	mIsNumLocked(false),
	mKeyHoldBehavior(nullptr)
{
	mLevelsSticky = true;
	mKeyHoldDelay = 1000ms;
	mKeyHoldRepeatPeriod = 100ms;

	for (const auto &key : mBehavior->GetKeys())
	{
		auto state = mKeyboard->Access(key.first / Generic::Click);

		state->AddValueChangedHandler(bind(&BasicTextInputMethod::HandleKeyIsClickedChanged, this, key.first, _1, _2));
	}

	mCaretMove =
		Access<shared_ptr<SimpleSignal<CaretOperation<any_text_iterator>>>>(Actions::Text::Caret::Move).get();

	mCaretInsert =
		Access<shared_ptr<SimpleSignal<CaretOperation<any_text>>>>(Actions::Text::Caret::Insert).get();

	mCaretErase =
		Access<shared_ptr<SimpleSignal<CaretOperation<any_text_iterator>>>>(Actions::Text::Caret::Erase).get();

	mCaretStartSelection =
		Access<shared_ptr<SimpleSignal<CaretOperation<void>>>>(Actions::Text::Caret::StartSelection).get();

	mCaretStopSelection =
		Access<shared_ptr<SimpleSignal<CaretOperation<void>>>>(Actions::Text::Caret::StopSelection).get();

	mPrimaryCaretCreatedConnection =
		Access<shared_ptr<SimpleSignal<shared_ptr<const TextCaret>>>>(Actions::Text::PrimaryCaretCreated)->
		AddSignaledHandler(bind(&BasicTextInputMethod::SetCaret, this, _1));

	mUiTickHandler = bind(&BasicTextInputMethod::HandleUiTick, this);
	XrUiSession::GetInstance().BeginInvokeOnUiThread(mUiTickHandler);
}

bool BasicTextInputMethod::GetLevelsSticky() const
{
	return mLevelsSticky;
}

void BasicTextInputMethod::SetLevelsSticky(bool levelsSticky)
{
	mLevelsSticky = levelsSticky;

	if (!mLevelsSticky)
		UnstickyModifiers();
}

steady_clock::duration BasicTextInputMethod::GetKeyHoldDelay() const
{
	return mKeyHoldDelay;
}

void BasicTextInputMethod::SetKeyHoldDelay(steady_clock::duration keyHoldDelay)
{
	mKeyHoldDelay = keyHoldDelay;
}

uint8_t BasicTextInputMethod::GetLevel() const
{
	return mLevel;
}

void BasicTextInputMethod::InvertLevel(uint8_t level)
{
	mLevel = mLevel xor level;
}

bool BasicTextInputMethod::GetIsCapsLocked() const
{
	return mIsCapsLocked;
}

void BasicTextInputMethod::InvertIsCapsLocked()
{
	mIsCapsLocked = !mIsCapsLocked;
}

bool BasicTextInputMethod::GetIsNumLocked() const
{
	return mIsNumLocked;
}

void BasicTextInputMethod::InvertIsNumLocked()
{
	mIsNumLocked = !mIsNumLocked;
}

void BasicTextInputMethod::UnstickyModifiers()
{
	fill(mCountByLevelShiftSticky.begin(), mCountByLevelShiftSticky.end(), 0);

	mLevel = 0;

	for (uint8_t levelShift = 0; levelShift < mCountByLevelShift.size(); ++levelShift)
	{
		if (mCountByLevelShift[levelShift])
			mLevel = mLevel | (1 << levelShift);
	}

	mCustomModifier = nullptr;
}

shared_ptr<const TextCaret> BasicTextInputMethod::GetCaret()
{
	return mCaret;
}

void BasicTextInputMethod::SetCaret(shared_ptr<const TextCaret> caret)
{
	mCaretRemovedConnection.disconnect();

	mCaret = move(caret);

	if (mCaret)
	{
		mCaretRemovedConnection = mCaret->AddRemovedHandler(bind(&BasicTextInputMethod::SetCaret, this, nullptr));
		UpdateKeyboardOutputs();
	}
	else
		ResetKeyboardOutputs();
}

void BasicTextInputMethod::CaretMove(any_text_iterator textPosition)
{
	if (mCaret)
		mCaretMove->Signal({ mCaret, textPosition });
}

void BasicTextInputMethod::CaretInsert(utf8_view obj)
{
	if (mCaret)
		mCaretInsert->Signal({ mCaret, obj });
}

void BasicTextInputMethod::CaretErase(any_text_iterator textPosition)
{
	if (mCaret)
		mCaretErase->Signal({ mCaret, textPosition });
}

void BasicTextInputMethod::CaretStartSelection()
{
	if (mCaret)
		mCaretStartSelection->Signal({ mCaret });
}

void BasicTextInputMethod::CaretStopSelection()
{
	if (mCaret)
		mCaretStopSelection->Signal({ mCaret });
}

namespace
{
	const KeyBehavior *GetKeyBehavior
	(
		const KeyboardBehavior &keyboard, Component<void> key,
		const CustomModifierKeyBehavior *customModifier
	)
	{
		if (keyboard.GetKeys().count(key))
		{
			const auto &original = keyboard[key];

			if (original.GetIsModifier())
				return &original;
			else if (customModifier and customModifier->GetKeys().count(key))
				return &(customModifier->GetKeys().at(key));
			else
				return &original;
		}
		else if (customModifier and customModifier->GetKeys().count(key))
			return &(customModifier->GetKeys().at(key));
		else
			return nullptr;
	}
}

void BasicTextInputMethod::UpdateKeyboardOutputs()
{
	Context context(this);

	for (const auto &key : mBehavior->GetKeys())
	{
		auto label = mKeyboard->TryAccess(key.first / Virtual::Keyboard::Label);

		if (label)
		{
			if (const auto keyBehavior = GetKeyBehavior(*mBehavior, key.first, mCustomModifier))
				(*label).get()->SetValue(keyBehavior->GetLabel(context));
			else
				(*label).get()->SetValue("");
		}
	}

	// TODO: Aux.Input TryAccess should return nullable shared_ptrs for shared_ptr typed components?
	if (auto level = mKeyboard->TryAccess(Virtual::Keyboard::Level))
		(*level).get()->SetValue(GetLevel());

	if (auto numLocked = mKeyboard->TryAccess(Virtual::Keyboard::NumLocked))
		(*numLocked).get()->SetValue(GetIsNumLocked());

	if (auto capsLocked = mKeyboard->TryAccess(Virtual::Keyboard::CapsLocked))
		(*capsLocked).get()->SetValue(GetIsCapsLocked());
}

void BasicTextInputMethod::ResetKeyboardOutputs()
{
	Context context(this);

	for (const auto &key : mBehavior->GetKeys())
	{
		auto label = mKeyboard->TryAccess(key.first / Virtual::Keyboard::Label);

		if (label)
			(*label).get()->SetValue(nullopt);
	}

	if (auto level = mKeyboard->TryAccess(Virtual::Keyboard::Level))
		(*level).get()->SetValue(0);

	if (auto numLocked = mKeyboard->TryAccess(Virtual::Keyboard::NumLocked))
		(*numLocked).get()->SetValue(false);

	if (auto capsLocked = mKeyboard->TryAccess(Virtual::Keyboard::CapsLocked))
		(*capsLocked).get()->SetValue(false);
}

void BasicTextInputMethod::HandleKeyIsClickedChanged
(
	Component<void> key, bool oldIsClicked, bool newIsClicked
)
{
	// TODO: How to handle repeats?

	if (mCaret)
	{
		if (oldIsClicked != newIsClicked)
		{
			if (const auto keyBehavior = GetKeyBehavior(*mBehavior, key, mCustomModifier))
			{
				Context context(this);

				if (!oldIsClicked and newIsClicked)
					keyBehavior->HandleClicked(context);
				else if (oldIsClicked and !newIsClicked)
					keyBehavior->HandleUnclicked(context);

				UpdateKeyboardOutputs();
			}
			else
				cout << "Keyboard Behavior does not support " << key.GetInfo().Name << " key." << endl;
		}
	}
}

void BasicTextInputMethod::HandleUiTick()
{
	if (mKeyHoldBehavior)
	{
		const auto now = steady_clock::now();
		Context context(this);

		/*
			We don't want to be repeating faster than the actual framerate,
			so we will only repeat at most once per frame.
		*/

		if (mKeyHoldNextRepeat <= now)
		{
			mKeyHoldBehavior->HandleClicked(context);
			mKeyHoldNextRepeat = now + mKeyHoldRepeatPeriod;
		}
	}

	XrUiSession::GetInstance().BeginInvokeOnUiThread(mUiTickHandler);
}
