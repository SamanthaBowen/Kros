#include "KeyLevelBehaviors.hpp"

#include "TextController.hpp"

using namespace std;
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

void KeyLevelNullBehavior::Execute(TextController &textController) const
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

void KeyLevelInsertBehavior::Execute(TextController &textController) const
{
	auto caret = textController.GetCaret();

	if (auto selection = caret->GetAttachedSelection())
	{
		selection->DeleteSelected();
		caret->StopAttachedSelection();
	}

	caret->Insert(mValue);
}

KeyLevelEraseBehavior::KeyLevelEraseBehavior(utf8 label, ContentDirection direction, TextUnit unit) :
	KeyLevelBehavior(label, true),
	mDirection(direction),
	mUnit(unit)
{
}

void KeyLevelEraseBehavior::Execute(TextController &textController) const
{
	auto caret = textController.GetCaret();

	if (auto selection = caret->GetAttachedSelection())
	{
		selection->DeleteSelected();
		caret->StopAttachedSelection();
	}
	else
		caret->Delete(mDirection, mUnit);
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

void KeyLevelMoveBehavior::Execute(TextController &textController) const
{
	auto caret = textController.GetCaret();

	if (mSelects)
		caret->StartAttachedSelection();
	else
		caret->StopAttachedSelection();

	caret->Move(mDirection, mUnit);
}

KeyLevelLevelLockBehavior::KeyLevelLevelLockBehavior(utf8 label, LockType lockType) :
	KeyLevelBehavior(label, false),
	mLockType(lockType)
{
}

void KeyLevelLevelLockBehavior::Execute(TextController &textController) const
{
	switch (mLockType)
	{
		case LockType::Caps:
			textController.InvertIsCapsLocked();
			break;
		case LockType::Num:
			textController.InvertIsNumLocked();
			break;
	}
}

KeyLevelLevelModifierBehavior::KeyLevelLevelModifierBehavior(utf8 label, uint8_t level) :
	KeyLevelBehavior(label, false),
	mLevel(level)
{
}

void KeyLevelLevelModifierBehavior::Execute(TextController &textController) const
{
	textController.InvertLevel(mLevel);
}
