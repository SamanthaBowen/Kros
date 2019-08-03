#ifndef Unicorn_Xr_Input_KeyLevelBehavior
#define Unicorn_Xr_Input_KeyLevelBehavior

#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_variant.hpp>
#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Input/Component.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"
#include "BasicTextInputMethod.hpp"

namespace Unicorn::Xr::Input
{
	class KeyBehavior;

	class KeyLevelBehavior
	{
		friend class Input::BasicTextInputMethod;

		public:
			KeyLevelBehavior(Utils::Text::utf8 label, bool maybeClearsLevel, bool alwaysShowsLabel = false);
			virtual ~KeyLevelBehavior() = default;

			virtual void Execute(BasicTextInputMethod::Context &context) const = 0;
		protected:
			// TODO: Forward Actions?
		private:
			Utils::Text::utf8 mLabel;
			bool mMaybeClearsLevel;
			bool mAlwaysShowsLabel;
	};

	class KeyLevelNullBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelNullBehavior(Utils::Text::utf8 label);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
	};

	class KeyLevelInsertBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelInsertBehavior(Utils::Text::utf8 value);
			KeyLevelInsertBehavior(Utils::Text::utf8 label, Utils::Text::utf8 value);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Utils::Text::utf8 mValue;
	};

	class KeyLevelEraseBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelEraseBehavior(Utils::Text::utf8 label, Flow::ContentDirection direction, TextUnit unit);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Flow::ContentDirection mDirection;
			TextUnit mUnit;
	};

	class KeyLevelMoveBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelMoveBehavior
			(
				Utils::Text::utf8 label,
				Flow::ContentDirection direction,
				TextUnit unit,
				bool selects
			);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			Flow::ContentDirection mDirection;
			TextUnit mUnit;
			bool mSelects;
	};

	class KeyLevelLevelLockBehavior :
		public KeyLevelBehavior
	{
		public:
			enum class LockType
			{
				Caps,
				Num
			};

			KeyLevelLevelLockBehavior(Utils::Text::utf8 label, LockType lockType);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			LockType mLockType;
	};

	class KeyLevelLevelModifierBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelLevelModifierBehavior(Utils::Text::utf8 label, uint8_t level);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			uint8_t mLevel;
	};

	class KeyLevelCustomModifierBehavior :
		public KeyLevelBehavior
	{
		friend class Input::BasicTextInputMethod;

		public:
			KeyLevelCustomModifierBehavior(Utils::Text::utf8 label, std::unordered_map<Aux::Input::Component<void>, KeyBehavior> keys);

			virtual void Execute(BasicTextInputMethod::Context &context) const override;
		private:
			std::unordered_map<Aux::Input::Component<void>, KeyBehavior> mKeys;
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
				Utils::Text::utf8 label,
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
			KeyLevelLevelLockBehavior,
			KeyLevelLevelModifierBehavior,
			KeyLevelCustomModifierBehavior,
			// TODO: KeyLevelInsertModeToggleBehavior,
			KeyLevelCustomBehavior
		>;
}

#include "KeyBehavior.hpp"

#endif
