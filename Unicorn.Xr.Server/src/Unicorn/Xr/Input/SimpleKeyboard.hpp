#ifndef Unicorn_Xr_Input_SimpleKeyboard
#define Unicorn_Xr_Input_SimpleKeyboard

#include <memory>
#include <unordered_map>

#include <Unicorn/Aux/Input/Controller.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>

#include "Unicorn/Xr/Sources/WrapperSource.hpp"

namespace Unicorn::Xr::Input
{
	class SimpleKeyboard :
		public Aux::Input::Controller
	{
		public:
			template <typename H>
			boost::signals2::connection AddKeyClickChangedHandler(H &&handler);
		protected:
			// TODO: Replace with Key?
			struct KeySources
			{
				std::shared_ptr<Sources::WrapperSource<bool>> Click;

				KeySources();
			};

			class KeyboardBuilder
			{
				friend SimpleKeyboard;

				public:
					KeyboardBuilder &AddKey(Aux::Input::Component<void> key) &;
					KeyboardBuilder &&AddKey(Aux::Input::Component<void> key) &&;

					KeyboardBuilder &AddKeys() &;
					KeyboardBuilder &&AddKeys() &&;

					template <typename Key0, typename... KeysRemaining>
					KeyboardBuilder &AddKeys(Key0 && key0, KeysRemaining &&... keysRemaining) &;

					template <typename Key0, typename... KeysRemaining>
					KeyboardBuilder &&AddKeys(Key0 && key0, KeysRemaining &&... keysRemaining) &&;
				private:
					std::unordered_map<Aux::Input::Component<void>, KeySources> mKeys;
					ControllerBuilder mControllerBuilder;

					void AddKeyImpl(Aux::Input::Component<void> key);
			};

			SimpleKeyboard(KeyboardBuilder &&builder);

			KeySources &GetKeySources(Aux::Input::Component<void> key);
		private:
			std::unordered_map<Aux::Input::Component<void>, KeySources> mKeys;

			boost::signals2::signal
			<
				void (Aux::Input::Component<void> key, bool oldValue, bool newValue)
			>
			mKeyClickChanged;
	};

	inline SimpleKeyboard::KeyboardBuilder &SimpleKeyboard::KeyboardBuilder::AddKey
	(Aux::Input::Component<void> key) &
	{
		AddKeyImpl(key);
		return *this;
	}

	inline SimpleKeyboard::KeyboardBuilder &&SimpleKeyboard::KeyboardBuilder::AddKey
	(Aux::Input::Component<void> key) &&
	{
		AddKeyImpl(key);
		return std::move(*this);
	}

	inline SimpleKeyboard::KeyboardBuilder &SimpleKeyboard::KeyboardBuilder::AddKeys() &
	{
		return *this;
	}

	inline SimpleKeyboard::KeyboardBuilder &&SimpleKeyboard::KeyboardBuilder::AddKeys() &&
	{
		return std::move(*this);
	}

	template <typename Key0, typename... KeysRemaining>
	inline SimpleKeyboard::KeyboardBuilder &SimpleKeyboard::KeyboardBuilder::AddKeys
	(Key0 && key0, KeysRemaining &&... keysRemaining) &
	{
		AddKeyImpl(std::forward<Key0>(key0));
		return AddKeys(std::forward<KeysRemaining>(keysRemaining)...);
	}

	template <typename Key0, typename... KeysRemaining>
	inline SimpleKeyboard::KeyboardBuilder &&SimpleKeyboard::KeyboardBuilder::AddKeys
	(Key0 && key0, KeysRemaining &&... keysRemaining) &&
	{
		AddKeyImpl(std::forward<Key0>(key0));
		return std::move(*this).AddKeys(std::forward<KeysRemaining>(keysRemaining)...);
	}

	template <typename H>
	inline boost::signals2::connection SimpleKeyboard::AddKeyClickChangedHandler(H &&handler)
	{
		return mKeyClickChanged.connect(std::forward<H>(handler));
	}
}

#endif
