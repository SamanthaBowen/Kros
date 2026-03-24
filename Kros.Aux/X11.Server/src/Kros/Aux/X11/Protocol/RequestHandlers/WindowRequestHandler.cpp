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

#include "WindowRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void WindowRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::CreateWindow:
			HandleCreateWindow(client, static_cast<const CreateWindow&>(request));
			break;
		case MajorOpcode::MapWindow:
			HandleMapWindow(client, static_cast<const MapWindow&>(request));
			break;
		case MajorOpcode::ConfigureWindow:
			HandleConfigureWindow(client, static_cast<const ConfigureWindow&>(request));
			break;
		case MajorOpcode::ChangeProperty:
			HandleChangeProperty(client, static_cast<const ChangeProperty&>(request));
			break;
		case MajorOpcode::GetProperty:
			HandleGetProperty(client, static_cast<const GetProperty&>(request));
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void WindowRequestHandler::HandleCreateWindow(Client &client, const CreateWindow &request)
{
	cout << "CreateWindow(" << request.GetId() << ", ...)" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);

	client.GetServer().CreateWindow
	(
		request.GetId(),
		request.GetClass(),
		request.GetParent(),
		request.GetVisual(),
		request.GetPoint(),
		request.GetSize(),
		request.GetBorderThickness(),
		request.GetDepth(),
		request.GetOptions()
	);
}

void WindowRequestHandler::HandleMapWindow(Client &client, const MapWindow &request)
{
	cout << "MapWindow(" << request.GetWindow()->GetId() << ")" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);

	request.GetWindow()->SetIsMapped(true);
}

void WindowRequestHandler::HandleConfigureWindow(Client &client, const ConfigureWindow &request)
{
	const auto window = request.GetWindow();

	cout << "ConfigureWindow(" << window->GetId() << ", ...)" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);

	// TODO: When Events get implemented, make sure this only triggers a change event once.
	if (const auto x = request.GetX())
		window->SetX(*x);
	if (const auto y = request.GetY())
		window->SetY(*y);
	if (const auto width = request.GetWidth())
		window->SetWidth(*width);
	if (const auto height = request.GetHeight())
		window->SetHeight(*height);
	if (const auto borderThickness = request.GetBorderThickness())
		window->SetBorderThickness(*borderThickness);

	if (const auto stackModeOpt = request.GetStackMode())
	{
		const auto stackMode = *stackModeOpt;

		if (const auto sibling = request.GetSibling())
		{
			// TODO: Implement Window stacking.
		}
		else
		{
			// TODO: Implement Window stacking.
		}
	}
	else if (request.GetSibling())
	{
		// TODO: Error.
	}
}

void WindowRequestHandler::HandleChangeProperty(Client &client, const ChangeProperty &request)
{
	cout << "ChangeProperty("
		<< request.GetWindow()->GetId() << ", "
		<< utf8(request.GetProperty()->GetName()) << ", "
		<< "..."
		<< ") -> ";

	switch (request.GetMode())
	{
		case ChangePropertyMode::Replace:
			cout << "Replaced" << endl;
			request.GetWindow()->SetProperty(request.GetProperty(), request.GetValue());
			break;
		default:
			// TODO: Handle Prepend and Append
			cout << "Prepend or Append" << endl;
			break;
	}

	client.GetTrueServer().SendWithoutExpectingReply(request);
}

void WindowRequestHandler::HandleGetProperty(Client &client, const GetProperty &request)
{
	cout << "GetProperty("
		<< request.GetWindow()->GetId() << ", "
		<< utf8(request.GetProperty_()->GetName()) << ", "
		<< "..." ", "
		<< (request.GetDelete() ? "delete" : "nodelete")
		<< ") -> ";

	const auto response = client.GetTrueServer().SendExpectingReply(request).get();

	if (const GetProperty::Reply *reply = dynamic_cast<const GetProperty::Reply *>(response.get()))
	{
		if (reply->GetBytesAfter() == 0)
		{
			if (request.GetDelete())
			{
				cout << "Deleted";
				request.GetWindow()->DeleteProperty(request.GetProperty_());
			}
			else if (request.GetOffsetInWords() == 0)
			{
				cout << "Full";
				request.GetWindow()->SetProperty(request.GetProperty_(), reply->GetValue());
			}
			else
				cout << "Partial";
		}
		else
			cout << "Partial";

		// TODO:
	}
	else
		cout << "Error?";

	cout << endl;

	client.SendResponse(*response);
}
