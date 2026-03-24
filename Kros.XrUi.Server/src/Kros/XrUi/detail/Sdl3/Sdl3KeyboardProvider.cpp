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

#include "Sdl3KeyboardProvider.hpp"

#include <map>
#include <SDL3/SDL_keyboard.h>

#include "Sdl3EventHandler.hpp"
#include "Sdl3Keyboard.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::signals2;
using namespace Kros::XrUi::detail;

struct Sdl3KeyboardProvider::Impl
{
	map<SDL_KeyboardID, std::shared_ptr<Sdl3Keyboard>> Keyboards;
	scoped_connection KeyboardDeviceEventOccurredConnection;
	scoped_connection KeyboardEventOccurredConnection;
};

Sdl3KeyboardProvider* Sdl3KeyboardProvider::GetInstance()
{
	static Sdl3KeyboardProvider sInstance;

	return &sInstance;
}

Sdl3KeyboardProvider::Sdl3KeyboardProvider() :
	mImpl(make_unique<Impl>())
{
	int keyboardsCount;
	auto keyboardsIter = SDL_GetKeyboards(&keyboardsCount);

	if (!keyboardsIter)
		throw logic_error("Failed to query SDL3 keyboards.");

	for (int i = 0; i < keyboardsCount; ++i)
	{
		const auto keyboardId = keyboardsIter[i];
		auto keyboard = make_shared<Sdl3Keyboard>(keyboardId);
		mImpl->Keyboards.emplace(keyboardId, keyboard);
		AddController(move(keyboard));
	}

	const auto eventHandler = Sdl3EventHandler::GetInstance();
	mImpl->KeyboardDeviceEventOccurredConnection = eventHandler->ConnectKeyboardDeviceEventOccuredHandler(bind(&Sdl3KeyboardProvider::HandleDeviceEvent, this, _1));
	mImpl->KeyboardEventOccurredConnection = eventHandler->ConnectKeyboardEventOccuredHandler(bind(&Sdl3KeyboardProvider::HandleEvent, this, _1));
}

Sdl3KeyboardProvider::~Sdl3KeyboardProvider()
{
}

vector<shared_ptr<Sdl3Keyboard>> Sdl3KeyboardProvider::GetControllers() const
{
	auto controllers = ControllerProvider::GetControllers();
	
	vector<shared_ptr<Sdl3Keyboard>> keyboards;
	keyboards.reserve(controllers.size());

	for (auto& controller : controllers)
		keyboards.push_back(static_pointer_cast<Sdl3Keyboard>(move(controller)));

	return keyboards;
}

void Sdl3KeyboardProvider::HandleDeviceEvent(const SDL_KeyboardDeviceEvent& event)
{
	switch (event.type)
	{
		case SDL_EVENT_KEYBOARD_ADDED:
		{
			auto keyboard = make_shared<Sdl3Keyboard>(event.which);
			mImpl->Keyboards.emplace(event.which, keyboard);
			AddController(move(keyboard));
		}
			break;
		case SDL_EVENT_KEYBOARD_REMOVED:
		{
			RemoveController(mImpl->Keyboards.at(event.which));
			mImpl->Keyboards.erase(event.which);
		}
			break;
		default:
			// TODO: Throw exception?
			break;
	}
}

void Sdl3KeyboardProvider::HandleEvent(const SDL_KeyboardEvent& event)
{
	mImpl->Keyboards.at(event.which)->HandleEvent(event);
}
