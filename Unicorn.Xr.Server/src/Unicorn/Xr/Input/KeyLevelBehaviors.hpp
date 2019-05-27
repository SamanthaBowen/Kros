#ifndef Unicorn_Xr_Input_KeyLevelBehavior
#define Unicorn_Xr_Input_KeyLevelBehavior

#include <unordered_map>

#include <Unicorn/Utils/Poly/poly_variant.hpp>
#include <Unicorn/Utils/Text/utf.hpp>
#include <Unicorn/Aux/Input/Component.hpp>

#include "Unicorn/Xr/Flow/ContentDirection.hpp"
#include "Unicorn/Xr/Widgets/TextCaret.hpp"

namespace Unicorn::Xr::Input
{
	class TextController;
	class KeyBehavior;

	class KeyLevelBehavior
	{
		friend class Input::TextController;

		public:
			KeyLevelBehavior(Utils::Text::utf8 label, bool maybeClearsLevel, bool alwaysShowsLabel = false);
			virtual ~KeyLevelBehavior() = default;

			virtual void Execute(TextController &textController) const = 0;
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

			virtual void Execute(TextController &textController) const override;
	};

	class KeyLevelInsertBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelInsertBehavior(Utils::Text::utf8 value);
			KeyLevelInsertBehavior(Utils::Text::utf8 label, Utils::Text::utf8 value);

			virtual void Execute(TextController &textController) const override;
		private:
			Utils::Text::utf8 mValue;
	};

	class KeyLevelEraseBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelEraseBehavior(Utils::Text::utf8 label, Flow::ContentDirection direction, TextUnit unit);

			virtual void Execute(TextController &textController) const override;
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

			virtual void Execute(TextController &textController) const override;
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

			virtual void Execute(TextController &textController) const override;
		private:
			LockType mLockType;
	};

	class KeyLevelLevelModifierBehavior :
		public KeyLevelBehavior
	{
		public:
			KeyLevelLevelModifierBehavior(Utils::Text::utf8 label, uint8_t level);

			virtual void Execute(TextController &textController) const override;
		private:
			uint8_t mLevel;
	};

	class KeyLevelCustomModifierBehavior :
		public KeyLevelBehavior
	{
		private:
			std::unordered_map<Aux::Input::Component<void>, KeyBehavior> mKeys;
	};

	class KeyLevelInsertModeToggleBehavior :
		public KeyLevelBehavior
	{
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
			KeyLevelInsertModeToggleBehavior
		>;
}

#include "KeyBehavior.hpp"

#endif
