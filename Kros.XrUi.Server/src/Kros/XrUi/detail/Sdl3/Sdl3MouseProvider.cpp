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

#include "Sdl3MouseProvider.hpp"

#include <map>
#include <SDL3/SDL_mouse.h>

#include "Sdl3EventHandler.hpp"
#include "Sdl3Mouse.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::signals2;
using namespace Kros::XrUi::detail;

struct Sdl3MouseProvider::Impl
{
	map<SDL_MouseID, std::shared_ptr<Sdl3Mouse>> Devices;
	scoped_connection DeviceEventOccurredConnection;
	scoped_connection MotionEventOccurredConnection;
	scoped_connection ButtonEventOccurredConnection;
	scoped_connection WheelEventOccurredConnection;
};

Sdl3MouseProvider* Sdl3MouseProvider::GetInstance()
{
	static Sdl3MouseProvider sInstance;

	return &sInstance;
}

Sdl3MouseProvider::Sdl3MouseProvider() :
	mImpl(make_unique<Impl>())
{
	int deviceCount;
	auto mouseIter = SDL_GetMice(&deviceCount);

	if (!mouseIter)
		throw logic_error("Failed to query SDL3 mice.");

	auto defaultMouse = make_shared<Sdl3Mouse>(0);
	mImpl->Devices.emplace(0, move(defaultMouse));

	for (int i = 0; i < deviceCount; ++i)
	{
		const auto mouseId = mouseIter[i];
		auto mouse = make_shared<Sdl3Mouse>(mouseId);
		mImpl->Devices.emplace(mouseId, move(mouse));
	}

	const auto eventHandler = Sdl3EventHandler::GetInstance();
	mImpl->DeviceEventOccurredConnection = eventHandler->ConnectMouseDeviceEventOccuredHandler(bind(&Sdl3MouseProvider::HandleDeviceEvent, this, _1));
	mImpl->MotionEventOccurredConnection = eventHandler->ConnectMouseMotionEventOccuredHandler(bind(&Sdl3MouseProvider::HandleMotionEvent, this, _1));
	mImpl->ButtonEventOccurredConnection = eventHandler->ConnectMouseButtonEventOccuredHandler(bind(&Sdl3MouseProvider::HandleButtonEvent, this, _1));
	mImpl->WheelEventOccurredConnection = eventHandler->ConnectMouseWheelEventOccuredHandler(bind(&Sdl3MouseProvider::HandleWheelEvent, this, _1));
}

Sdl3MouseProvider::~Sdl3MouseProvider()
{
}

vector<shared_ptr<Sdl3Mouse>> Sdl3MouseProvider::GetControllers() const
{
	vector<shared_ptr<Sdl3Mouse>> controllers;
	controllers.reserve(mImpl->Devices.size());

	for (const auto& deviceById : mImpl->Devices)
		controllers.push_back(deviceById.second);

	return controllers;
}

void Sdl3MouseProvider::HandleDeviceEvent(const SDL_MouseDeviceEvent& event)
{
	switch (event.type)
	{
		case SDL_EVENT_MOUSE_ADDED:
		{
			auto device = make_shared<Sdl3Mouse>(event.which);
			mImpl->Devices.emplace(event.which, device);
		}
			break;
		case SDL_EVENT_MOUSE_REMOVED:
		{
			mImpl->Devices.erase(event.which);
		}
			break;
		default:
			// TODO: Throw exception?
			break;
	}
}

void Sdl3MouseProvider::HandleMotionEvent(const SDL_MouseMotionEvent& event)
{
	mImpl->Devices.at(event.which)->HandleEvent(event);
}

void Sdl3MouseProvider::HandleButtonEvent(const SDL_MouseButtonEvent& event)
{
	mImpl->Devices.at(event.which)->HandleEvent(event);
}

void Sdl3MouseProvider::HandleWheelEvent(const SDL_MouseWheelEvent& event)
{
	mImpl->Devices.at(event.which)->HandleEvent(event);
}
