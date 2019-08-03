#include "KeyboardBehavior.hpp"

#include <Unicorn/Aux/Input/Components/Keyboard.hpp>

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;

KeyboardBehavior::KeyboardBehavior()
{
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
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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
	Component<void> component,
	utf8 englishName,
	optional<utf8> symbolName,
	ContentDirection direction
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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
	Component<void> component,
	utf8 englishName,
	optional<utf8> symbolName,
	KeyLevelLevelLockBehavior::LockType lockType
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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
	Component<void> component,
	Utils::Text::utf8 englishName,
	std::optional<Utils::Text::utf8> symbolName,
	uint8_t level
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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
	Component<void> component,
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
		make_tuple(component),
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
	Component<void> component,
	utf8 value,
	utf8 opName,
	ContentDirection direction,
	TextUnit unit
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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
	Component<void> component,
	utf8 value, utf8 opName,
	ContentDirection direction
)
{
	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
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

void KeyboardBehavior::AddCustomModifierKey
(
	Component<void> component,
	utf8 englishName, optional<utf8> symbolName,
	unordered_map<Component<void>, KeyBehavior> keys
)
{
	utf8 name = symbolName ? (englishName + '\n' + *symbolName) : englishName;

	mKeys.emplace
	(
		piecewise_construct,
		make_tuple(component),
		make_tuple
		(
			false,
			false,
			make_tuple(in_place_type<KeyLevelCustomModifierBehavior>, name, keys),
			make_tuple(in_place_type<KeyLevelCustomModifierBehavior>, name, keys),
			make_tuple(in_place_type<KeyLevelCustomModifierBehavior>, name, keys),
			make_tuple(in_place_type<KeyLevelCustomModifierBehavior>, name, keys)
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
		context.CaretMove(caret->GetOffsetTextPosition(ContentDirection::PreviousLine, TextUnit::Document));
		context.CaretStartSelection();
		context.CaretMove(caret->GetOffsetTextPosition(ContentDirection::NextLine, TextUnit::Document));
	}

	void Copy(BasicTextInputMethod::Context &context)
	{
		const auto &caret = context.GetCaret();

		if (const auto selection = caret->GetAttachedSelection())
			context.GetClipboard().MakeClip(selection->GetSelected());
	}

	void Cut(BasicTextInputMethod::Context &context)
	{
		const auto &caret = context.GetCaret();

		if (const auto selection = caret->GetAttachedSelection())
		{
			context.GetClipboard().MakeClip(selection->GetSelected());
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
	KeyLevelNullBehavior nop("");
	KeyLevelCustomBehavior selectAll("Select All", &SelectAll);
	KeyLevelCustomBehavior copy("Copy", &Copy);
	KeyLevelCustomBehavior cut("Cut", &Cut);
	KeyLevelCustomBehavior paste("Paste", &Paste);

	// TODO: This is also where Undo and Redo would be. As proper EditInputMethod Actions.

	AddCustomModifierKey
	(
		component,
		"Ctrl", "\u2388",
		{
			{
				Keyboard::A,
				KeyBehavior
				(
					false, false,
					selectAll, nop, nop, nop
				)
			},
			{
				Keyboard::C,
				KeyBehavior
				(
					false, false,
					copy, nop, nop, nop
				)
			},
			{
				Keyboard::V,
				KeyBehavior
				(
					false, false,
					paste, nop, nop, nop
				)
			},
			{
				Keyboard::X,
				KeyBehavior
				(
					false, false,
					cut, nop, nop, nop
				)
			},
			{
				Keyboard::Home,
				KeyBehavior
				(
					false, false,
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc Begin", ContentDirection::PreviousLine, TextUnit::Document, false),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc Begin", ContentDirection::PreviousLine, TextUnit::Document, true),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc Begin", ContentDirection::PreviousLine, TextUnit::Document, false),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc Begin", ContentDirection::PreviousLine, TextUnit::Document, true)
				)
			},
			{
				Keyboard::End,
				KeyBehavior
				(
					false, false,
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc End", ContentDirection::NextLine, TextUnit::Document, false),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc End", ContentDirection::NextLine, TextUnit::Document, true),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc End", ContentDirection::NextLine, TextUnit::Document, false),
					make_tuple(in_place_type<KeyLevelMoveBehavior>, "Doc End", ContentDirection::NextLine, TextUnit::Document, true)
				)
			}
		}
	);
}
