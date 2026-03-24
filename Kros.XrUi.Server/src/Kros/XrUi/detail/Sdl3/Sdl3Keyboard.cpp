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

#include "Sdl3Keyboard.hpp"

#include <Kros/Aux/Input/SimpleSignal.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>
#include <Kros/Aux/Input/Components/Sdl3KeycodeMapping.hpp>
#include <Kros/Aux/Input/Variables/StorageVariable.hpp>

#include "Kros/XrUi/Input/Components/Sdl3.hpp"

using namespace std;
using namespace boost::signals2;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::Aux::Input::Variables;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Components;

namespace
{
	const Sdl3KeycodeMapping& GetSdl3KeycodeMapping()
	{
		static Sdl3KeycodeMapping sMapping;

		return sMapping;
	}

	Component<void> GetKrosComponent(SDL_Keycode sdl3)
	{
		return GetSdl3KeycodeMapping().GetKrosComponent(move(sdl3));
	}

	optional<SDL_Keycode> TryGetSdl3Keycode(Component<void> kros)
	{
		return GetSdl3KeycodeMapping().TryGetSdl3Keycode(move(kros));
	}

	struct Key
	{
		StorageVariable<bool>* Click;
		SimpleSignal<void>* Repeat;
	};
}

struct Sdl3Keyboard::Impl
{
	std::map<SDL_Keycode, Key> Keys;
};

Controller::ControllerBuilder Sdl3Keyboard::CreateKeyboardBuilder()
{
	auto keyboardBuilder = Controller::ControllerBuilder();

	for (const auto key : SimpleKeyboard::GetDefaultKeys())
	{
		keyboardBuilder.AddField(key / Generic::Click, false);
		keyboardBuilder.AddField(key / Sdl3::Keyboard::Repeat);
	}

	return keyboardBuilder;
}

Sdl3Keyboard::Sdl3Keyboard(SDL_KeyboardID id) :
	SimpleKeyboard(CreateKeyboardBuilder()),
	mId(id),
	mImpl(make_unique<Impl>())
{
	for (const auto keyComponent : GetDefaultKeys())
	{
		if (const auto sdl3Key = TryGetSdl3Keycode(keyComponent))
		{
			Key key;
			key.Click = Access<shared_ptr<StorageVariable<bool>>>(keyComponent / Generic::Click).get();
			key.Repeat = Access<shared_ptr<SimpleSignal<void>>>(keyComponent / Sdl3::Keyboard::Repeat).get();

			mImpl->Keys.emplace(*sdl3Key, move(key));
		}
	}
}

Sdl3Keyboard::~Sdl3Keyboard()
{
}

void Sdl3Keyboard::HandleEvent(const SDL_KeyboardEvent& event)
{
	switch (event.type)
	{
		case SDL_EVENT_KEY_DOWN:
		case SDL_EVENT_KEY_UP:
		{
			const auto component = GetKrosComponent(event.key);
			const auto oldValue = mImpl->Keys.at(event.key).Click->GetValue();

			// TODO: Update values atomicly then trigger component events.
			mImpl->Keys.at(event.key).Click->SetValue(event.down);
			if (event.repeat)
				mImpl->Keys.at(event.key).Repeat->Signal();

			mKeyClickChanged(component, oldValue, event.down);

			if (event.repeat)
				mKeyRepeated(component);
		}
			break;
		default:
			// TODO: Throw exception?
			break;
	}
}
