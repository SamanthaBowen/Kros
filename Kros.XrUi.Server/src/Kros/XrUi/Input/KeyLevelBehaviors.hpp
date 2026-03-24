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

#ifndef Kros_XrUi_Input_KeyLevelBehavior
#define Kros_XrUi_Input_KeyLevelBehavior

#include <unordered_map>

#include <Kros/Utils/Poly/poly_variant.hpp>
#include <Kros/Utils/Text/utf.hpp>
#include <Kros/Aux/Input/Component.hpp>

#include "Kros/XrUi/Layout/Direction.hpp"
#include "Kros/XrUi/TextCaret.hpp"
#include "BasicTextInputMethod.hpp"

namespace Kros::XrUi::Input
{
	class NormalKeyBehavior;

	//! \brief Represents the behavior of a normal keyboard key for a specific level (e.g. unshifted, Shifted).
	class KeyLevelBehavior
	{
		friend class Input::NormalKeyBehavior;

		public:
			KeyLevelBehavior
			(
				Utils::Text::utf8 regularLabel,
				Utils::Text::utf8 symbolLabel,
				bool unstickiesLevel,
				bool alwaysShowsLabel = false
			);
			virtual ~KeyLevelBehavior() = default;

			virtual void Execute(BasicTextInputMethod::Context &context) const = 0;
		protected:
			// TODO: Forward Actions?
		private:
			Utils::Text::utf8 mLabelRegular;
			Utils::Text::utf8 mLabelSymbol;
			bool mUnstickiesLevel;
			bool mAlwaysShowsLabel;
	};

	//! \brief Represents the behavior of a key at a specific level with no function.
	class KeyLevelNullBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelNullBehavior(Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
	};

	//! \brief Represents the behavior of a key at a specific level that inserts a piece of text at the current caret.
	class KeyLevelInsertBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelInsertBehavior(Utils::Text::utf8 value);
			KeyLevelInsertBehavior
			(
				Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel,
				Utils::Text::utf8 value
			);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Utils::Text::utf8 mValue;
	};

	//! \brief Represents the behavior of a key at a specific level that erases text of a given unit in a given direction at the current caret.
	class KeyLevelEraseBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelEraseBehavior
			(
				Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel,
				Layout::Direction direction, TextUnit unit
			);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Layout::Direction mDirection;
			TextUnit mUnit;
	};

	//! \brief Represents the behavior of a key at a specific level that moves current caret in a given direction by a given unit.
	class KeyLevelMoveBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelMoveBehavior
			(
				Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel,
				Layout::Direction direction,
				TextUnit unit,
				bool selects
			);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Layout::Direction mDirection;
			TextUnit mUnit;
			bool mSelects;
	};

	// TODO:
	/*
	class KeyLevelInsertModeToggleBehavior :
		public KeyLevelBehavior
	{
		// TODO:
	};
	*/

	class KeyLevelCustomBehavior :
		public KeyLevelBehavior
	{
		friend class Input::BasicTextInputMethod;

		public:
			KeyLevelCustomBehavior
			(
				Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel,
				std::function<void(BasicTextInputMethod::Context &context)> function
			);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			std::function<void(BasicTextInputMethod::Context &context)> mFunction;
	};

	using KeyLevelBehaviorVariant =
		Utils::poly_variant
		<
			KeyLevelBehavior,
			KeyLevelNullBehavior,
			KeyLevelInsertBehavior,
			KeyLevelEraseBehavior,
			KeyLevelMoveBehavior,
			// TODO: KeyLevelInsertModeToggleBehavior,
			KeyLevelCustomBehavior
		>;
}

#include "KeyBehaviors.hpp"

#endif
