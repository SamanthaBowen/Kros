#include "KeyLevelBehaviors.hpp"

#include "BasicTextInputMethod.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;

KeyLevelBehavior::KeyLevelBehavior(utf8 label, bool maybeClearsLevel, bool alwaysShowsLabel) :
	mLabel(label),
	mMaybeClearsLevel(maybeClearsLevel),
	mAlwaysShowsLabel(alwaysShowsLabel)
{
}

KeyLevelNullBehavior::KeyLevelNullBehavior(utf8 label) :
	KeyLevelBehavior(label, false)
{
}

void KeyLevelNullBehavior::Execute(BasicTextInputMethod::Context &context) const
{
}

KeyLevelInsertBehavior::KeyLevelInsertBehavior(utf8 value) :
	KeyLevelInsertBehavior(value, value)
{
}

KeyLevelInsertBehavior::KeyLevelInsertBehavior(utf8 label, utf8 value) :
	KeyLevelBehavior(label, true),
	mValue(value)
{
}

void KeyLevelInsertBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	auto caret = context.GetCaret();

	if (auto selection = caret->GetAttachedSelection())
	{
		context.CaretErase(selection->GetOppositeCaret(caret.get())->GetTextPosition());
		context.CaretStopSelection();
	}

	context.CaretInsert(mValue);
}

KeyLevelEraseBehavior::KeyLevelEraseBehavior(utf8 label, ContentDirection direction, TextUnit unit) :
	KeyLevelBehavior(label, true),
	mDirection(direction),
	mUnit(unit)
{
}

void KeyLevelEraseBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	auto caret = context.GetCaret();

	if (auto selection = caret->GetAttachedSelection())
	{
		context.CaretErase(selection->GetOppositeCaret(caret.get())->GetTextPosition());
		context.CaretStopSelection();
	}
	else
		context.CaretErase(caret->GetOffsetTextPosition(mDirection, mUnit));
}

KeyLevelMoveBehavior::KeyLevelMoveBehavior
(
	utf8 label,
	ContentDirection direction,
	TextUnit unit,
	bool selects
) :
	KeyLevelBehavior(label, false),
	mDirection(direction),
	mUnit(unit),
	mSelects(selects)
{
}

void KeyLevelMoveBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	auto caret = context.GetCaret();

	if (mSelects)
		context.CaretStartSelection();
	else
		context.CaretStopSelection();

	context.CaretMove(caret->GetOffsetTextPosition(mDirection, mUnit));
}

KeyLevelLevelLockBehavior::KeyLevelLevelLockBehavior(utf8 label, LockType lockType) :
	KeyLevelBehavior(label, false),
	mLockType(lockType)
{
}

void KeyLevelLevelLockBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	switch (mLockType)
	{
		case LockType::Caps:
			context.InvertIsCapsLocked();
			break;
		case LockType::Num:
			context.InvertIsNumLocked();
			break;
	}
}

KeyLevelLevelModifierBehavior::KeyLevelLevelModifierBehavior(utf8 label, uint8_t level) :
	KeyLevelBehavior(label, false),
	mLevel(level)
{
}

void KeyLevelLevelModifierBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	context.InvertLevel(mLevel);
}

KeyLevelCustomModifierBehavior::KeyLevelCustomModifierBehavior
(
	utf8 label,
	unordered_map<Component<void>, KeyBehavior> keys
) :
	KeyLevelBehavior(move(label), false, true),
	mKeys(move(keys))
{
}

void KeyLevelCustomModifierBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	context.SetCustomModifier(this);
}

KeyLevelCustomBehavior::KeyLevelCustomBehavior
(
	utf8 label, function<void(BasicTextInputMethod::Context &context)> function
) :
	KeyLevelBehavior(move(label), true, true),
	mFunction(move(function))
{
}

void KeyLevelCustomBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	mFunction(context);
}
