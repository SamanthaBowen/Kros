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

#include "KeyboardBehavior.hpp"

#include <Kros/Aux/Input/Components/Keyboard.hpp>

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Input;

KeyboardBehavior::KeyboardBehavior()
{
}

void KeyboardBehavior::AddNullKey(Component<void> component)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			true,
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", ""),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", ""),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", ""),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", "")
		)
	);
}

void KeyboardBehavior::AddLetterKey
(
	Component<void> component,
	utf8 lowercase,
	utf8 uppercase,
	optional<utf8> level2,
	optional<utf8> level3
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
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
	Component<void> component,
	utf8 level0,
	optional<utf8> level1,
	optional<utf8> level2,
	optional<utf8> level3
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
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
	Component<void> component,
	utf8 englishName,
	optional<utf8> symbolName,
	utf8 value
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			false,
			make_tuple(in_place_type<KeyLevelInsertBehavior>, englishName, symbol, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, englishName, symbol, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, englishName, symbol, value),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, englishName, symbol, value)
		)
	);
}

void KeyboardBehavior::AddEraseKey
(
	Component<void> component,
	utf8 englishName,
	optional<utf8> symbolName,
	Layout::Direction direction
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			false,
			make_tuple(in_place_type<KeyLevelEraseBehavior>, englishName, symbol, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, englishName, symbol, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, englishName, symbol, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, englishName, symbol, direction, TextUnit::Character)
		)
	);
}

void KeyboardBehavior::AddLevelLockKey
(
	Component<void> component,
	utf8 englishName,
	optional<utf8> symbolName,
	LevelLockKeyBehavior::LockType lockType
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<LevelLockKeyBehavior>,
			englishName, symbol, lockType
		)
	);
}

void KeyboardBehavior::AddLevelModifierKey
(
	Component<void> component,
	Utils::Text::utf8 englishName,
	std::optional<Utils::Text::utf8> symbolName,
	uint8_t level
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<LevelModifierKeyBehavior>,
			englishName, symbol, level
		)
	);
}

void KeyboardBehavior::AddCaretNavigationKey
(
	Component<void> component,
	Utils::Text::utf8 englishName,
	std::optional<Utils::Text::utf8> symbolName,
	Layout::Direction flow,
	TextUnit unit
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			false,
			make_tuple(in_place_type<KeyLevelMoveBehavior>, englishName, symbol, flow, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, englishName, symbol, flow, unit, true),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, englishName, symbol, flow, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, englishName, symbol, flow, unit, true)
		)
	);
}

void KeyboardBehavior::AddNumNullKey
(
	Component<void> component,
	utf8 value
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			true,
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", ""),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", ""),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value),
			make_tuple(in_place_type<KeyLevelNullBehavior>, "", "")
		)
	);
}

void KeyboardBehavior::AddNumCaretNavigationKey
(
	Component<void> component,
	utf8 value,
	utf8 opEnglishName, utf8 opSymbol,
	Layout::Direction direction,
	TextUnit unit
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			true,
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opEnglishName, opSymbol, direction, unit, false),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opEnglishName, opSymbol, direction, unit, true),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value),
			make_tuple(in_place_type<KeyLevelMoveBehavior>, opEnglishName, opSymbol, direction, unit, false)
		)
	);
}

void KeyboardBehavior::AddNumEraseKey
(
	Component<void> component,
	utf8 value,
	utf8 opEnglishName, utf8 opSymbol,
	Layout::Direction direction
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<NormalKeyBehavior>,
			false,
			true,
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opEnglishName, opSymbol, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opEnglishName, opSymbol, direction, TextUnit::Character),
			make_tuple(in_place_type<KeyLevelInsertBehavior>, value),
			make_tuple(in_place_type<KeyLevelEraseBehavior>, opEnglishName, opSymbol, direction, TextUnit::Character)
		)
	);
}

void KeyboardBehavior::AddCustomModifierKey
(
	Component<void> component,
	utf8 englishName, optional<utf8> symbolName,
	unordered_map<Component<void>, NormalKeyBehavior> keys
)
{
	utf8 symbol = symbolName ? move(*symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			in_place_type<CustomModifierKeyBehavior>,
			englishName, symbol, keys
		)
	);
}

namespace
{
	void SelectAll(BasicTextInputMethod::Context &context)
	{
		// TODO: any_text_iterator(segment_type::document, -+1)

		const auto &caret = context.GetCaret();

		context.CaretStopSelection();
		context.CaretMove(caret->GetOffsetTextPosition(Layout::Direction::PreviousLine, TextUnit::Document));
		context.CaretStartSelection();
		context.CaretMove(caret->GetOffsetTextPosition(Layout::Direction::NextLine, TextUnit::Document));
	}

	void Copy(BasicTextInputMethod::Context &context)
	{
		const auto &caret = context.GetCaret();

		if (const auto selection = caret->GetAttachedSelection())
			context.GetClipboard().CreateClip(selection->GetSelected());
	}

	void Cut(BasicTextInputMethod::Context &context)
	{
		const auto &caret = context.GetCaret();

		if (const auto selection = caret->GetAttachedSelection())
		{
			context.GetClipboard().CreateClip(selection->GetSelected());
			context.CaretErase(selection->GetOppositeCaret(caret.get())->GetTextPosition());
			context.CaretStopSelection();
		}
	}

	void Paste(BasicTextInputMethod::Context &context)
	{
		const auto &caret = context.GetCaret();

		if (auto clip = context.GetClipboard().GetPrimaryClip())
		{
			if (auto value = clip->GetValue())
			{
				if (auto selection = caret->GetAttachedSelection())
				{
					context.CaretErase(selection->GetOppositeCaret(caret.get())->GetTextPosition());
					context.CaretStopSelection();
				}

				context.CaretInsert(*value);
			}
		}
	}
}

void KeyboardBehavior::AddControlKey(Component<void> component)
{
	KeyLevelNullBehavior nop("", "");
	KeyLevelCustomBehavior selectAll("Select All", "\u21F1\u21F2", &SelectAll);
	KeyLevelCustomBehavior copy("Copy", "\u2398", &Copy);
	KeyLevelCustomBehavior cut("Cut", "\u2702", &Cut);
	KeyLevelCustomBehavior paste("Paste", "✓", &Paste);
	KeyLevelMoveBehavior docBegin("Doc Begin", "\u21F1", Layout::Direction::PreviousLine, TextUnit::Document, false);
	KeyLevelMoveBehavior docBeginSelecting("Doc Begin", "\u21F1", Layout::Direction::PreviousLine, TextUnit::Document, true);
	KeyLevelMoveBehavior docEnd("Doc End", "\u21F2", Layout::Direction::NextLine, TextUnit::Document, false);
	KeyLevelMoveBehavior docEndSelecting("Doc End", "\u21F2", Layout::Direction::NextLine, TextUnit::Document, true);

	// TODO: This is also where Undo and Redo would be. As proper EditInputMethod Actions.

	AddCustomModifierKey
	(
		component,
		"Ctrl", "\u2388",
		{
			{
				Keyboard::A,
				NormalKeyBehavior
				(
					false, false,
					selectAll, nop, nop, nop
				)
			},
			{
				Keyboard::C,
				NormalKeyBehavior
				(
					false, false,
					copy, nop, nop, nop
				)
			},
			{
				Keyboard::V,
				NormalKeyBehavior
				(
					false, false,
					paste, nop, nop, nop
				)
			},
			{
				Keyboard::X,
				NormalKeyBehavior
				(
					false, false,
					cut, nop, nop, nop
				)
			},
			{
				Keyboard::Home,
				NormalKeyBehavior
				(
					false, false,
					docBegin, docBeginSelecting, docBegin, docBeginSelecting
				)
			},
			{
				Keyboard::End,
				NormalKeyBehavior
				(
					false, false,
					docEnd, docEndSelecting, docEnd, docEndSelecting
				)
			}
		}
	);
}
