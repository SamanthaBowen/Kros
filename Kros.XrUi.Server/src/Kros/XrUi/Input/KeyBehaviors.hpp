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

#ifndef Kros_XrUi_Input_KeyBehavior
#define Kros_XrUi_Input_KeyBehavior

#include <tuple>

#include "KeyLevelBehaviors.hpp"
#include "BasicTextInputMethod.hpp"

namespace Kros::XrUi::Input
{
	//! \brief Represents the behavior of a keyboard key for the BasicTextInputMethod.
	class KeyBehavior
	{
		public:
			virtual ~KeyBehavior() = default;

			//! \brief Get the label to display on a virtual keyboard.
			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const = 0;

			/*!
				\brief Get whether the key is a modifier.

				Keys that are considered modifiers can not have their behaviour replaced with custom modifiers like Ctrl.
			*/
			bool GetIsModifier() const;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const = 0;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const = 0;
		protected:
			KeyBehavior(bool isModifier);
		private:
			bool mIsModifier;
	};

	//! \brief Represents the behavior of a normal keyboard key with different modifiers (such as Shift).
	class NormalKeyBehavior :
		public KeyBehavior
	{
		public:
			template <typename T0, typename T1, typename T2, typename T3>
			NormalKeyBehavior
			(
				bool capsLockShifts, bool isNumPadKey,
				T0 &&level0,
				T1 &&level1,
				T2 &&level2,
				T3 &&level3
			);

			template <typename... T0, typename... T1, typename... T2, typename... T3>
			NormalKeyBehavior
			(
				bool capsLockShifts,
				bool isNumPadKey,
				std::tuple<T0...> level0Args,
				std::tuple<T1...> level1Args,
				std::tuple<T2...> level2Args,
				std::tuple<T3...> level3Args
			);

			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const override;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const override;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const override;

			/*!
				\brief Whether whether Caps Lock is treated as a Shift (+1 level) for this key.

				Commonly, this is true for alphabetical keys and false for other keys.

				If this is true, Caps Lock and an actual Shift will cancel.
			*/
			constexpr bool GetCapsLockShifts() const;

			/*!
				\brief Whether whether Num Lock modifies the level for this key.

				Commonly, this is only true for number pad keys.
			*/
			constexpr bool GetIsNumPadKey() const;

			constexpr const KeyLevelBehavior &GetLevel0() const;	//!< Get the behaviour when the current level is 0 (no modifiers).
			constexpr const KeyLevelBehavior &GetLevel1() const;	//!< Get the behaviour when the current level is 1 (Shift).
			constexpr const KeyLevelBehavior &GetLevel2() const;	//!< Get the behaviour when the current level is 2 (AltGr).
			constexpr const KeyLevelBehavior &GetLevel3() const;	//!< Get the behaviour when the current level is 3 (Shift+AltGr).

			//! \brief Get the behaviour when the current level is the same as the specified level.
			constexpr const KeyLevelBehavior &operator[](uint8_t level) const;
		private:
			bool mCapsLockShifts;
			bool mIsNumPadKey;
			bool mRepeats;
			KeyLevelBehaviorVariant mLevel0;
			KeyLevelBehaviorVariant mLevel1;
			KeyLevelBehaviorVariant mLevel2;
			KeyLevelBehaviorVariant mLevel3;

			template
			<
				typename... T0,
				typename... T1,
				typename... T2,
				typename... T3,
				size_t... I0,
				size_t... I1,
				size_t... I2,
				size_t... I3
			>
			NormalKeyBehavior
			(
				bool capsLockShifts,
				bool isNumPadKey,
				std::tuple<T0...> level0Args,
				std::tuple<T1...> level1Args,
				std::tuple<T2...> level2Args,
				std::tuple<T3...> level3Args,
				std::index_sequence<I0...> is0,
				std::index_sequence<I1...> is1,
				std::index_sequence<I2...> is2,
				std::index_sequence<I3...> is3
			);
	};

	//! \brief Represents the behavior of a level modifier keyboard key (e.g. Shift and AltGr).
	class LevelModifierKeyBehavior :
		public KeyBehavior
	{
		public:
			/*!
				\param name The name of this key (e.g. "Shift" or "AltGr").
				\param symbol The language-neutral symbol of this key (e.g. "⇧" for Shift).
				\param level The level to add to the current level when this key is active.
			*/
			LevelModifierKeyBehavior(Utils::Text::utf8 name, Utils::Text::utf8 symbol, uint8_t level);

			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const override;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const override;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const override;
		private:
			Utils::Text::utf8 mName;
			Utils::Text::utf8 mSymbol;
			uint8_t mLevel;
	};

	//! \brief Represents the behavior of a level lock keyboard key (e.g. Caps Lock).
	class LevelLockKeyBehavior :
		public KeyBehavior
	{
		public:
			enum class LockType
			{
				Caps,
				Num
			};

			/*!
				\param name The name of this key (e.g. "Caps Lock").
				\param symbol The language-neutral symbol of this key (e.g. "⇪" for Caps Lock).
			*/
			LevelLockKeyBehavior(Utils::Text::utf8 name, Utils::Text::utf8 symbol, LockType lockType);

			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const override;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const override;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const override;
		private:
			Utils::Text::utf8 mName;
			Utils::Text::utf8 mSymbol;
			LockType mLockType;
	};

	// TODO: Switch to SpecialModifier and have command sequences be stored in KeyboardBehavior.
	//! \brief Represents the behavior of a special modifier keyboard key (e.g. Ctrl).
	class CustomModifierKeyBehavior :
		public KeyBehavior
	{
		friend class Input::BasicTextInputMethod;

		public:
			/*!
				\param name The name of this key (e.g. "Ctrl").
				\param symbol The language-neutral symbol of this key (e.g. "⎈" for Ctrl).
				\param keys The map from key components to key behaviors to switch to when this key is active.
			*/
			CustomModifierKeyBehavior
			(
				Utils::Text::utf8 name, Utils::Text::utf8 symbol,
				std::unordered_map<Aux::Input::Component<void>, NormalKeyBehavior> keys
			);

			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const override;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const override;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const override;

			const std::unordered_map<Aux::Input::Component<void>, NormalKeyBehavior> &GetKeys() const;
		private:
			Utils::Text::utf8 mName;
			Utils::Text::utf8 mSymbol;
			std::unordered_map<Aux::Input::Component<void>, NormalKeyBehavior> mKeys;
	};

	//! \brief Represents the behavior of a keyboard key with no function.
	class NullKeyBehavior :
		public KeyBehavior
	{
		friend class Input::BasicTextInputMethod;

		public:
			NullKeyBehavior();

			virtual Utils::Text::utf8_view GetLabel(BasicTextInputMethod::Context &context) const override;

			virtual void HandleClicked(BasicTextInputMethod::Context &context) const override;
			virtual void HandleUnclicked(BasicTextInputMethod::Context &context) const override;
	};

	using KeyBehaviorVariant =
		Utils::poly_variant
		<
			KeyBehavior,
			NormalKeyBehavior,
			LevelModifierKeyBehavior,
			LevelLockKeyBehavior,
			CustomModifierKeyBehavior,
			NullKeyBehavior
		>;

	inline KeyBehavior::KeyBehavior(bool isModifier) :
		mIsModifier(isModifier)
	{
	}

	inline bool KeyBehavior::GetIsModifier() const
	{
		return mIsModifier;
	}

	template<typename T0, typename T1, typename T2, typename T3>
	inline NormalKeyBehavior::NormalKeyBehavior
	(
		bool capsLockShifts, bool isNumPadKey,
		T0 &&level0,
		T1 &&level1,
		T2 &&level2,
		T3 &&level3
	) :
		KeyBehavior(false),
		mCapsLockShifts(capsLockShifts),
		mIsNumPadKey(isNumPadKey),
		mRepeats(true),
		mLevel0(std::forward<T0>(level0)),
		mLevel1(std::forward<T1>(level1)),
		mLevel2(std::forward<T2>(level2)),
		mLevel3(std::forward<T3>(level3))
	{
	}

	template <typename... T0, typename... T1, typename... T2, typename... T3>
	inline NormalKeyBehavior::NormalKeyBehavior
	(
		bool capsLockShifts,
		bool isNumPadKey,
		std::tuple<T0...> level0Args,
		std::tuple<T1...> level1Args,
		std::tuple<T2...> level2Args,
		std::tuple<T3...> level3Args
	) :
		NormalKeyBehavior
		(
			capsLockShifts,
			isNumPadKey,
			level0Args,
			level1Args,
			level2Args,
			level3Args,
			std::make_index_sequence<sizeof...(T0)>(),
			std::make_index_sequence<sizeof...(T1)>(),
			std::make_index_sequence<sizeof...(T2)>(),
			std::make_index_sequence<sizeof...(T3)>()
		)
	{
	}

	template
	<
		typename... T0,
		typename... T1,
		typename... T2,
		typename... T3,
		size_t... I0,
		size_t... I1,
		size_t... I2,
		size_t... I3
	>
	inline NormalKeyBehavior::NormalKeyBehavior
	(
		bool capsLockShifts,
		bool isNumPadKey,
		std::tuple<T0...> level0Args,
		std::tuple<T1...> level1Args,
		std::tuple<T2...> level2Args,
		std::tuple<T3...> level3Args,
		std::index_sequence<I0...> is0,
		std::index_sequence<I1...> is1,
		std::index_sequence<I2...> is2,
		std::index_sequence<I3...> is3
	) :
		KeyBehavior(false),
		mCapsLockShifts(capsLockShifts),
		mIsNumPadKey(isNumPadKey),
		mRepeats(true),
		mLevel0(std::get<I0>(level0Args)...),
		mLevel1(std::get<I1>(level1Args)...),
		mLevel2(std::get<I2>(level2Args)...),
		mLevel3(std::get<I3>(level3Args)...)
	{
	}

	inline constexpr bool NormalKeyBehavior::GetCapsLockShifts() const
	{
		return mCapsLockShifts;
	}

	inline constexpr bool NormalKeyBehavior::GetIsNumPadKey() const
	{
		return mIsNumPadKey;
	}

	inline constexpr const KeyLevelBehavior &NormalKeyBehavior::GetLevel0() const
	{
		return *mLevel0;
	}

	inline constexpr const KeyLevelBehavior &NormalKeyBehavior::GetLevel1() const
	{
		return *mLevel1;
	}

	inline constexpr const KeyLevelBehavior &NormalKeyBehavior::GetLevel2() const
	{
		return *mLevel2;
	}

	inline constexpr const KeyLevelBehavior &NormalKeyBehavior::GetLevel3() const
	{
		return *mLevel3;
	}

	inline constexpr const KeyLevelBehavior &NormalKeyBehavior::operator[](uint8_t level) const
	{
		switch (level)
		{
			case 0:
				return *mLevel0;
			case 1:
				return *mLevel1;
			case 2:
				return *mLevel2;
			case 3:
				return *mLevel3;
		}

		throw std::logic_error("Invalid Key Level");
	}

	inline
	const std::unordered_map<Aux::Input::Component<void>, NormalKeyBehavior> &
	CustomModifierKeyBehavior::GetKeys() const
	{
		return mKeys;
	}
}

#endif
