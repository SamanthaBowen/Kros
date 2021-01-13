#include "KeyLevelBehaviors.hpp"

#include "BasicTextInputMethod.hpp"

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::Utils::Text;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Input;

KeyLevelBehavior::KeyLevelBehavior
(
	utf8 regularLabel, utf8 symbolLabel,
	bool unstickiesLevel, bool alwaysShowsLabel
) :
	mLabelRegular(move(regularLabel)),
	mLabelSymbol(move(symbolLabel)),
	mUnstickiesLevel(unstickiesLevel),
	mAlwaysShowsLabel(alwaysShowsLabel)
{
}

KeyLevelNullBehavior::KeyLevelNullBehavior(utf8 regularLabel, utf8 symbolLabel) :
	KeyLevelBehavior(regularLabel, symbolLabel, false)
{
}

void KeyLevelNullBehavior::Execute(BasicTextInputMethod::Context &context) const
{
}

KeyLevelInsertBehavior::KeyLevelInsertBehavior(utf8 value) :
	KeyLevelInsertBehavior(value, value, value)
{
}

KeyLevelInsertBehavior::KeyLevelInsertBehavior(utf8 regularLabel, utf8 symbolLabel, utf8 value) :
	KeyLevelBehavior(move(regularLabel), move(symbolLabel), true),
	mValue(move(value))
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

KeyLevelEraseBehavior::KeyLevelEraseBehavior
(
	utf8 regularLabel, utf8 symbolLabel, Layout::Direction direction, TextUnit unit
) :
	KeyLevelBehavior(move(regularLabel), move(symbolLabel), true),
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
	utf8 regularLabel, utf8 symbolLabel,
	Layout::Direction direction,
	TextUnit unit,
	bool selects
) :
	KeyLevelBehavior(regularLabel, symbolLabel, false),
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

KeyLevelCustomBehavior::KeyLevelCustomBehavior
(
	utf8 regularLabel, utf8 symbolLabel,
	function<void(BasicTextInputMethod::Context &context)> function
) :
	KeyLevelBehavior(move(regularLabel), move(symbolLabel), true, true),
	mFunction(move(function))
{
}

void KeyLevelCustomBehavior::Execute(BasicTextInputMethod::Context &context) const
{
	mFunction(context);
}
