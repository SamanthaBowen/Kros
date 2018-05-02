#ifndef Unicorn_Xr_Input_KeyboardBehavior
#define Unicorn_Xr_Input_KeyboardBehavior

#include <optional>
#include <unordered_map>

#include "KeyBehavior.hpp"
#include "KeyLevelBehaviors.hpp"
#include "KeySymbol.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Input
{
	class KeyboardBehavior
	{
		public:
			KeyboardBehavior();

			const std::unordered_map<KeySymbol, KeyBehavior> &GetKeys() const;

			const KeyBehavior &operator[](KeySymbol keySymbol) const;
		protected:
			void AddLetterKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 lowercase,
				Utils::Text::utf8 uppercase,
				std::optional<Utils::Text::utf8> level2 = std::nullopt,
				std::optional<Utils::Text::utf8> level3 = std::nullopt
			);

			void AddNumberOrSymbolKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 level0,
				std::optional<Utils::Text::utf8> level1 = std::nullopt,
				std::optional<Utils::Text::utf8> level2 = std::nullopt,
				std::optional<Utils::Text::utf8> level3 = std::nullopt
			);

			void AddSpecialInsertKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Utils::Text::utf8 value
			);

			void AddEraseKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Flow::ContentDirection direction
			);

			void AddLevelLockKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				KeyLevelLevelLockBehavior::LockType lockType
			);

			void AddLevelModifierKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				uint8_t level
			);

			void AddCaretNavigationKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 englishName,
				std::optional<Utils::Text::utf8> symbolName,
				Flow::ContentDirection direction,
				TextUnit unit
			);

			void AddNumNullKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 value
			);

			void AddNumCaretNavigationKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 value,
				Utils::Text::utf8 opName,
				Flow::ContentDirection direction,
				TextUnit unit
			);

			void AddNumEraseKey
			(
				KeySymbol symbol,
				Utils::Text::utf8 value,
				Utils::Text::utf8 opName,
				Flow::ContentDirection direction
			);
		private:
			std::unordered_map<KeySymbol, KeyBehavior> mKeys;
	};

	inline const std::unordered_map<KeySymbol, KeyBehavior> &KeyboardBehavior::GetKeys() const
	{
		return mKeys;
	}

	inline const KeyBehavior &KeyboardBehavior::operator[](KeySymbol keySymbol) const
	{
		return mKeys.at(keySymbol);
	}
}
}
}

#endif
