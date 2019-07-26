#define BOOST_BIND_NO_PLACEHOLDERS

#include "TextController.hpp"

#include <functional>
#include <Unicorn/Aux/Input/Access.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Widgets;

TextController::TextController
(
	const shared_ptr<Controller> &keyboard,
	const shared_ptr<KeyboardBehavior> &behavior
) :
	mKeyboard(keyboard),
	mBehavior(behavior),
	mLevel(0),
	mIsCapsLocked(false),
	mIsNumLocked(false)
{
	for (const auto &key : mBehavior->GetKeys())
	{
		auto state = Access(*keyboard, key.first / Generic::Click);

		state->AddValueChangedHandler(bind(&TextController::HandleKeyIsPressedChanged, this, key.first, _1, _2));
	}
}

shared_ptr<TextCaret> TextController::GetCaret()
{
	return mCaret;
}

void TextController::SetCaret(shared_ptr<TextCaret> caret)
{
	mCaret = move(caret);
}

void TextController::InvertLevel(uint8_t level)
{
	mLevel = mLevel xor level;
}

void TextController::InvertIsCapsLocked()
{
	mIsCapsLocked = !mIsCapsLocked;
}

void TextController::InvertIsNumLocked()
{
	mIsNumLocked = !mIsNumLocked;
}

void TextController::HandleKeyIsPressedChanged(Component<void> key, bool oldIsPressed, bool newIsPressed)
{
	if (mCaret)
	{
		if (!oldIsPressed && newIsPressed)
		{
			if (mBehavior->GetKeys().count(key))
			{
				const auto &keyBehavior = (*mBehavior)[key];

				auto level = mLevel;

				if (mIsCapsLocked and keyBehavior.GetCapsLockShifts())
					level = level xor 1;
				if (mIsNumLocked and keyBehavior.GetIsNumPadKey())
					level = level | 2;

				const auto &keyLevelBehavior = keyBehavior[level];

				keyLevelBehavior.Execute(*this);

				if (keyLevelBehavior.mMaybeClearsLevel)
					mLevel = 0;
			}
			else
				cout << "Keyboard Behavior does not support " << key.GetInfo().Name << " key." << endl;
		}
	}
}
