#define BOOST_BIND_NO_PLACEHOLDERS

#include "BasicTextInputMethod.hpp"

#include <functional>
#include <Unicorn/Aux/Input/Access.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>

#include "KeyboardBehavior.hpp"
#include "Actions/Text.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Clipboards;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Widgets;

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

void BasicTextInputMethod::Context::InvertLevel(uint8_t level) { mOwner->InvertLevel(level); }
void BasicTextInputMethod::Context::InvertIsCapsLocked() { mOwner->InvertIsCapsLocked(); }
void BasicTextInputMethod::Context::InvertIsNumLocked() { mOwner->InvertIsNumLocked(); }

void BasicTextInputMethod::Context::SetCustomModifier(const KeyLevelCustomModifierBehavior *modifier)
{
	mOwner->mCustomModifer = modifier;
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
	mCustomModifer(nullptr),
	mLevel(0),
	mIsCapsLocked(false),
	mIsNumLocked(false)
{
	for (const auto &key : mBehavior->GetKeys())
	{
		auto state = mKeyboard->Access(key.first / Generic::Click);

		state->AddValueChangedHandler(bind(&BasicTextInputMethod::HandleKeyIsPressedChanged, this, key.first, _1, _2));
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
		AddSignaledHandler([this](const auto &caret) { SetCaret(caret); });
}

shared_ptr<const TextCaret> BasicTextInputMethod::GetCaret()
{
	return mCaret;
}

void BasicTextInputMethod::SetCaret(shared_ptr<const TextCaret> caret)
{
	mCaret = move(caret);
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

void BasicTextInputMethod::InvertLevel(uint8_t level)
{
	mLevel = mLevel xor level;
}

void BasicTextInputMethod::InvertIsCapsLocked()
{
	mIsCapsLocked = !mIsCapsLocked;
}

void BasicTextInputMethod::InvertIsNumLocked()
{
	mIsNumLocked = !mIsNumLocked;
}

void BasicTextInputMethod::HandleKeyIsPressedChanged(Component<void> key, bool oldIsPressed, bool newIsPressed)
{
	// TODO: How to handle repeats?

	if (mCaret)
	{
		if (!oldIsPressed and newIsPressed)
		{
			if
			(
				mCustomModifer ?
					mCustomModifer->mKeys.count(key) :
					mBehavior->GetKeys().count(key)
			)
			{
				const auto &keyBehavior =
					mCustomModifer ? mCustomModifer->mKeys.at(key) : (*mBehavior)[key];

				auto level = mLevel;

				if (mIsCapsLocked and keyBehavior.GetCapsLockShifts())
					level = level xor 1;
				if (mIsNumLocked and keyBehavior.GetIsNumPadKey())
					level = level | 2;

				const auto &keyLevelBehavior = keyBehavior[level];

				Context context(this);

				keyLevelBehavior.Execute(context);

				if (keyLevelBehavior.mMaybeClearsLevel)
				{
					mLevel = 0;
					mCustomModifer = nullptr;
				}
			}
			else
				cout << "Keyboard Behavior does not support " << key.GetInfo().Name << " key." << endl;
		}

		// TODO: Shift, AltGr, and Custom Release?
	}
}
