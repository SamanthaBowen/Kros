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

#include "DispatchingRequestHandler.hpp"

#include <Kros/Utils/Math/Functions.hpp>

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"

// Core Handlers
#include "AtomRequestHandler.hpp"
#include "ColormapRequestHandler.hpp"
#include "GcRequestHandler.hpp"
#include "ServerRequestHandler.hpp"
#include "WindowRequestHandler.hpp"
#include "ExtensionRequestHandler.hpp"

// Extension Handlers
#include "BigRequestsRequestHandler.hpp"
#include "GeRequestHandler.hpp"
#include "KeyboardRequestHandler.hpp"
#include "GlxRequestHandler.hpp"

using namespace std;
using namespace Kros::Utils::Math;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

DispatchingRequestHandler::DispatchingRequestHandler(Server &server)
{
	const auto atomHandler = make_shared<AtomRequestHandler>();
	const auto serverHandler = make_shared<ServerRequestHandler>();
	const auto windowHandler = make_shared<WindowRequestHandler>();

	// TODO: Add Handlers.
	AddHandler(MajorOpcode::CreateWindow, windowHandler);
	AddHandler(MajorOpcode::MapWindow, windowHandler);
	AddHandler(MajorOpcode::ConfigureWindow, windowHandler);
	AddHandler(MajorOpcode::InternAtom, atomHandler);
	// TODO: AddHandler(MajorOpcode::GetAtomName, atomHandler);
	AddHandler(MajorOpcode::ChangeProperty, windowHandler);
	AddHandler(MajorOpcode::GetProperty, windowHandler);
	AddHandler(MajorOpcode::GetInputFocus, serverHandler);
	AddHandler(MajorOpcode::CreateGC, make_shared<GcRequestHandler>());
	AddHandler(MajorOpcode::CreateColormap, make_shared<ColormapRequestHandler>());
	AddHandler(MajorOpcode::QueryExtension, make_shared<ExtensionRequestHandler>());

	AddHandler(server.GetExtensionManager().BigRequests, make_shared<BigRequestsRequestHandler>());
	AddHandler(server.GetExtensionManager().GenericEvents, make_shared<GeRequestHandler>());
	AddHandler(server.GetExtensionManager().Keyboard, make_shared<KeyboardRequestHandler>());
	AddHandler(server.GetExtensionManager().Glx, make_shared<GlxRequestHandler>());
}

void DispatchingRequestHandler::Handle(Client &client, const Request &request)
{
	auto majorOpcode = request.GetMajorOpcode();

	if (mSubhandlers.count(majorOpcode))
		mSubhandlers.at(majorOpcode)->Handle(client, request);
	else
	{
		// Update the unregistered extensions and try again.

		UpdateUnregisteredExtensions();

		if (mSubhandlers.count(majorOpcode))
			mSubhandlers.at(majorOpcode)->Handle(client, request);
		else
		{
			cout << "Unsupported Major Opcode: " << to_string(majorOpcode) << endl;

			client.GetTrueServer().SendWithoutExpectingReply(request);
		}
	}
}

void DispatchingRequestHandler::AddHandler(MajorOpcode majorOpcode, shared_ptr<RequestHandler> subhandler)
{
	mSubhandlers.emplace(majorOpcode, move(subhandler));
}

void DispatchingRequestHandler::AddHandler(Extension *extension, shared_ptr<RequestHandler> subhandler)
{
	mUnregisteredExtensionSubhandlers.emplace_back(extension, move(subhandler));
	UpdateUnregisteredExtensions();
}

void DispatchingRequestHandler::UpdateUnregisteredExtensions()
{
	auto itr = mUnregisteredExtensionSubhandlers.begin();

	while (itr != mUnregisteredExtensionSubhandlers.end())
	{
		Extension *extension = itr->first;

		if (extension->GetIsRegistered())
		{
			AddHandler(extension->GetMajorOpcode(), move(itr->second));

			// Post-fix increment so we get the next iterator before erasing.
			mUnregisteredExtensionSubhandlers.erase(itr++);
		}
		else
			++itr;
	}
}
