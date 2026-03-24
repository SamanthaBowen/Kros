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

#include "KeyBehaviors.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::XrUi::Input;

utf8_view NormalKeyBehavior::GetLabel(BasicTextInputMethod::Context &context) const
{
	auto level = context.GetLevel();

	if (context.GetIsCapsLocked() and GetCapsLockShifts())
		level = level xor 1;
	if (context.GetIsNumLocked() and GetIsNumPadKey())
		level = level | 2;

	return (*this)[level].mLabelSymbol;
}

void NormalKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
	auto level = context.GetLevel();

	if (context.GetIsCapsLocked() and GetCapsLockShifts())
		level = level xor 1;
	if (context.GetIsNumLocked() and GetIsNumPadKey())
		level = level | 2;

	const auto &keyLevelBehavior = (*this)[level];

	keyLevelBehavior.Execute(context);

	if (keyLevelBehavior.mUnstickiesLevel)
		context.UnstickyModifiers();

	if (mRepeats)
		context.SetKeyHold(this);
}

void NormalKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
	context.SetKeyHold(nullptr);
}

LevelModifierKeyBehavior::LevelModifierKeyBehavior(utf8 name, utf8 symbol, uint8_t level) :
	KeyBehavior(true),
	mName(move(name)),
	mSymbol(move(symbol)),
	mLevel(level)
{
}

utf8_view LevelModifierKeyBehavior::GetLabel(BasicTextInputMethod::Context &context) const
{
	return mSymbol;
}

void LevelModifierKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
	context.AddLevelSet(mLevel);
}

void LevelModifierKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
	context.RemoveLevelSet(mLevel);
}

LevelLockKeyBehavior::LevelLockKeyBehavior(utf8 name, utf8 symbol, LockType lockType) :
	KeyBehavior(true),
	mName(move(name)),
	mSymbol(move(symbol)),
	mLockType(lockType)
{
}

utf8_view LevelLockKeyBehavior::GetLabel(BasicTextInputMethod::Context &context) const
{
	return mSymbol;
}

void LevelLockKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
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

void LevelLockKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
}

CustomModifierKeyBehavior::CustomModifierKeyBehavior
(
	utf8 name, utf8 symbol,
	unordered_map<Component<void>, NormalKeyBehavior> keys
) :
	KeyBehavior(true),
	mName(move(name)),
	mSymbol(move(symbol)),
	mKeys(move(keys))
{
}

utf8_view CustomModifierKeyBehavior::GetLabel(BasicTextInputMethod::Context &context) const
{
	return mSymbol;
}

void CustomModifierKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
	context.SetKeyHold(nullptr);
	context.SetCustomModifier(this);
}

void CustomModifierKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
	// TODO: Remove Set Custom Modifier
}

NullKeyBehavior::NullKeyBehavior() :
	KeyBehavior(false)
{
}

utf8_view NullKeyBehavior::GetLabel(BasicTextInputMethod::Context &context) const
{
	return "";
}

void NullKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
}

void NullKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
}
