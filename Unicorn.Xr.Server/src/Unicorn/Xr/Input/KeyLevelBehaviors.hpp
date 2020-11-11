#ifndef Unicorn_Xr_Input_KeyLevelBehavior
#define Unicorn_Xr_Input_KeyLevelBehavior

#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_variant.hpp>
#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Input/Component.hpp>

#include "Unicorn/Xr/Layout/Direction.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "BasicTextInputMethod.hpp"

namespace Unicorn::Xr::Input
{
	class NormalKeyBehavior;

	/*!
		\brief Represents the behavior of a normal keyboard key for a given level (e.g. unshifted, Shifted).
	*/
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

	class KeyLevelNullBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelNullBehavior(Utils::Text::utf8 regularLabel, Utils::Text::utf8 symbolLabel);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
	};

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

	class KeyLevelInsertModeToggleBehavior :
		public KeyLevelBehavior
	{
		// TODO:
	};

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
