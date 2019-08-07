#include "KeyBehaviors.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Input;

void NormalKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
	auto level = context.GetLevel();

	if (context.GetIsCapsLocked() and GetCapsLockShifts())
		level = level xor 1;
	if (context.GetIsNumLocked() and GetIsNumPadKey())
		level = level | 2;

	const auto &keyLevelBehavior = (*this)[level];

	keyLevelBehavior.Execute(context);

	if (keyLevelBehavior.mMaybeClearsLevel)
		context.UnstickyModifiers();

	if (mRepeats)
		context.SetKeyHold(this);
}

void NormalKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
	context.SetKeyHold(nullptr);
}

LevelModifierKeyBehavior::LevelModifierKeyBehavior(utf8 name, uint8_t level) :
	KeyBehavior(true),
	mName(move(name)),
	mLevel(level)
{
}

void LevelModifierKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
	context.AddLevelSet(mLevel);
}

void LevelModifierKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
	context.RemoveLevelSet(mLevel);
}

LevelLockKeyBehavior::LevelLockKeyBehavior(utf8 name, LockType lockType) :
	KeyBehavior(true),
	mName(move(name)),
	mLockType(lockType)
{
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
	utf8 name, unordered_map<Component<void>, NormalKeyBehavior> keys
) :
	KeyBehavior(true),
	mName(move(name)),
	mKeys(move(keys))
{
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

void NullKeyBehavior::HandleClicked(BasicTextInputMethod::Context &context) const
{
}

void NullKeyBehavior::HandleUnclicked(BasicTextInputMethod::Context &context) const
{
}
