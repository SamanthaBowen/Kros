#ifndef Unicorn_Xr_Input_KeyboardBehavior
#define Unicorn_Xr_Input_KeyboardBehavior

#include <optional>
#include <unordered_map>

#include <Unicorn/Aux/Input/Component.hpp>

#include "KeyBehaviors.hpp"
#include "KeyLevelBehaviors.hpp"

namespace Unicorn::Xr::Input
{
	/*!
		\brief Stores the behavior of each keyboard key for BasicTextInputMethods.
	*/
	class KeyboardBehavior
	{
		public:
			KeyboardBehavior();

			const std::unordered_map<Aux::Input::Component<void>, KeyBehaviorVariant> &GetKeys() const;

			const KeyBehavior &operator[](Aux::Input::Component<void> component) const;
		protected:
			void AddNullKey(Aux::Input::Component<void> component);

			void AddLetterKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 lowercase,
				Utils::Text::utf8 uppercase,
				std::optional<Utils::Text::utf8> level2 = std::nullopt,
				std::optional<Utils::Text::utf8> level3 = std::nullopt
			);

			void AddNumberOrSymbolKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 level0,
				std::optional<Utils::Text::utf8> level1 = std::nullopt,
				std::optional<Utils::Text::utf8> level2 = std::nullopt,
				std::optional<Utils::Text::utf8> level3 = std::nullopt
			);

			void AddSpecialInsertKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Utils::Text::utf8 value
			);

			void AddEraseKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Layout::Direction direction
			);

			void AddLevelLockKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				LevelLockKeyBehavior::LockType lockType
			);

			void AddLevelModifierKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				uint8_t level
			);

			void AddCaretNavigationKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Layout::Direction direction,
				TextUnit unit
			);

			void AddNumNullKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 value
			);

			void AddNumCaretNavigationKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 value,
				Utils::Text::utf8 opEnglishName, Utils::Text::utf8 opSymbol,
				Layout::Direction direction,
				TextUnit unit
			);

			void AddNumEraseKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 value,
				Utils::Text::utf8 opEnglishName, Utils::Text::utf8 opSymbol,
				Layout::Direction direction
			);

			void AddCustomModifierKey
			(
				Aux::Input::Component<void> component,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				std::unordered_map<Aux::Input::Component<void>, NormalKeyBehavior> keys
			);

			void AddControlKey(Aux::Input::Component<void> component);
		private:
			std::unordered_map<Aux::Input::Component<void>, KeyBehaviorVariant> mKeys;
	};

	inline const std::unordered_map<Aux::Input::Component<void>, KeyBehaviorVariant> &KeyboardBehavior::GetKeys() const
	{
		return mKeys;
	}

	inline const KeyBehavior &KeyboardBehavior::operator[](Aux::Input::Component<void> component) const
	{
		return mKeys.at(component);
	}
}

#endif
