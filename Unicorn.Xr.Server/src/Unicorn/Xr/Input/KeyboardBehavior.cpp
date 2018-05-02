#include "KeyboardBehavior.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;

KeyboardBehavior::KeyboardBehavior()
{
}

void KeyboardBehavior::AddLetterKey
(
	KeySymbol symbol,
	utf8 lowercase,
	utf8 uppercase,
	optional<utf8> level2,
	optional<utf8> level3
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			true,
			false,
			make_tuple(in_place_type<KeyLevelInsertBehavior>, lowercase),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, uppercase),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, level2 ? *level2 : lowercase),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, level3 ? *level3 : uppercase)
		)
	);
}

void KeyboardBehavior::AddNumberOrSymbolKey
(
	KeySymbol symbol,
	utf8 level0,
	optional<utf8> level1,
	optional<utf8> level2,
	optional<utf8> level3
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelInsertBehavior>, level0),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, level1 ? *level1 : level0),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, level2 ? *level2 : level0),
			make_tuple
			(
				in_place_type<KeyLevelInsertBehavior>,
				level3 ?
					*level3 :
					(
						level2 ?
							*level2 :
							(level1 ? *level1 : level0)
					)
			)
		)
	);
}

void KeyboardBehavior::AddSpecialInsertKey
(
	KeySymbol symbol,
	utf8 englishName,
	optional<utf8> symbolName,
	utf8 value
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelInsertBehavior>, name, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, name, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, name, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, name, value)
		)
	);
}

void KeyboardBehavior::AddEraseKey
(
	KeySymbol symbol,
	utf8 englishName,
	optional<utf8> symbolName,
	ContentDirection direction
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelEraseBehavior>, name, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, name, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, name, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, name, direction, TextUnit::Character)
		)
	);
}

void KeyboardBehavior::AddLevelLockKey
(
	KeySymbol symbol,
	utf8 englishName,
	optional<utf8> symbolName,
	KeyLevelLevelLockBehavior::LockType lockType
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelLevelLockBehavior>, name, lockType),
			make_tuple(in_place_type<KeyLevelLevelLockBehavior>, name, lockType),
			make_tuple(in_place_type<KeyLevelLevelLockBehavior>, name, lockType),
			make_tuple(in_place_type<KeyLevelLevelLockBehavior>, name, lockType)
		)
	);
}

void KeyboardBehavior::AddLevelModifierKey
(
	KeySymbol symbol,
	Utils::Text::utf8 englishName,
	std::optional<Utils::Text::utf8> symbolName,
	uint8_t level
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelLevelModifierBehavior>, name, level),
			make_tuple(in_place_type<KeyLevelLevelModifierBehavior>, name, level),
			make_tuple(in_place_type<KeyLevelLevelModifierBehavior>, name, level),
			make_tuple(in_place_type<KeyLevelLevelModifierBehavior>, name, level)
		)
	);
}

void KeyboardBehavior::AddCaretNavigationKey
(
	KeySymbol symbol,
	Utils::Text::utf8 englishName,
	std::optional<Utils::Text::utf8> symbolName,
	ContentDirection flow,
	TextUnit unit
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelMoveBehavior>, name, flow, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, name, flow, unit, true),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, name, flow, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, name, flow, unit, true)
		)
	);
}

void KeyboardBehavior::AddNumNullKey
(
	KeySymbol symbol,
	utf8 value
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			true,
			make_tuple(in_place_type<KeyLevelNullBehavior>, ""),
			make_tuple(in_place_type<KeyLevelNullBehavior>, ""),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value, value),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "")
		)
	);
}

void KeyboardBehavior::AddNumCaretNavigationKey
(
	KeySymbol symbol,
	utf8 value,
	utf8 opName,
	ContentDirection direction,
	TextUnit unit
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			true,
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opName, direction, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opName, direction, unit, true),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value, value),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opName, direction, unit, false)
		)
	);
}

void KeyboardBehavior::AddNumEraseKey
(
	KeySymbol symbol,
	utf8 value,
	utf8 opName,
	ContentDirection direction
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(symbol),
		make_tuple
		(
			false,
			true,
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opName, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opName, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value, value),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opName, direction, TextUnit::Character)
		)
	);
}
