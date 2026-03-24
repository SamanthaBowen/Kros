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

#include "GlxRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void GlxRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *glx = client.GetServer().GetExtensionManager().Glx;

	if (glx->GetOwns(request.GetMajorOpcode()))
	{
		const Glx::Request &requestGlx = static_cast<const Glx::Request &>(request);

		switch (requestGlx.GetMinorOpcode())
		{
			case Glx::MinorOpcode::QueryVersion:
				HandleQueryVersion(client, static_cast<const Glx::QueryVersion&>(requestGlx));
				break;
			case Glx::MinorOpcode::GetVisualConfigs:
				HandleGetVisualConfigs(client, static_cast<const Glx::GetVisualConfigs&>(requestGlx));
				break;
			case Glx::MinorOpcode::QueryServerString:
				HandleQueryServerString(client, static_cast<const Glx::QueryServerString&>(requestGlx));
				break;
			case Glx::MinorOpcode::GetFBConfigs:
				HandleGetFBConfigs(client, static_cast<const Glx::GetFBConfigs&>(requestGlx));
				break;
			case Glx::MinorOpcode::SetClientInfo2ARB:
				HandleSetClientInfo2ARB(client, static_cast<const Glx::SetClientInfo2ARB&>(requestGlx));
				break;
			default:
				HandleUnknownRequest(client, requestGlx);
				break;
		}
	}
	else
		throw logic_error("Internal Kros Error: Handler screwed up.");
}

void GlxRequestHandler::HandleQueryVersion(Client &client, const Glx::QueryVersion &request)
{
	cout << "GlxQueryVersion("
		<< request.GetVersion().Major
		<< "." << request.GetVersion().Minor
		<< ") -> ";

	// TODO: Handle, don't forward.
	const auto response = client.GetTrueServer().SendExpectingReply(request).get();

	if (auto reply = dynamic_cast<const Glx::QueryVersion::Reply *>(response.get()))
	{
		cout
			<< reply->GetVersion().Major
			<< "." << reply->GetVersion().Minor;
	}
	else
		cout << "ERROR";

	cout << endl;

	client.SendResponse(*response);
}

void GlxRequestHandler::HandleGetVisualConfigs(Client &client, const Glx::GetVisualConfigs &request)
{
	cout << "GlxGetVisualConfigs(...) -> ";

	// TODO: Handle, don't forward.
	const auto response = client.GetTrueServer().SendExpectingReply(request).get();

	if (auto reply = dynamic_cast<const Glx::GetVisualConfigs::Reply *>(response.get()))
	{
		cout << "OK";

		for (const auto &visualGlxInfo : reply->GetVisualGlxInfos())
			visualGlxInfo.first->SetGlxInfo(visualGlxInfo.second);
	}
	else
		cout << "ERROR";

	cout << endl;

	client.SendResponse(*response);
}

void GlxRequestHandler::HandleQueryServerString(Client &client, const Glx::QueryServerString &request)
{
	cout << "GlxQueryServerString(..., " << int(request.GetStringId()) << ") -> ";

	// TODO: Handle, don't forward.
	const auto response = client.GetTrueServer().SendExpectingReply(request).get();

	if (auto reply = dynamic_cast<const Glx::QueryServerString::Reply *>(response.get()))
		cout << "\"" << reply->GetString() << "\"";
	else
		cout << "ERROR";

	cout << endl;

	client.SendResponse(*response);
}

void GlxRequestHandler::HandleGetFBConfigs(Client &client, const Glx::GetFBConfigs &request)
{
	cout << "GetFBConfigs(...) -> ";

	// TODO: Handle, don't forward.
	const auto response = client.GetTrueServer().SendExpectingReply(request).get();

	if (auto reply = dynamic_cast<const Glx::GetFBConfigs::Reply *>(response.get()))
	{
		cout << "OK";

		for (const auto &glxFbConfigInfo : reply->GetFramebufferConfigInfos())
			request.GetScreen()->AddGlxFramebufferConfig(glxFbConfigInfo);
	}
	else
		cout << "ERROR";

	cout << endl;

	client.SendResponse(*response);
}

void GlxRequestHandler::HandleSetClientInfo2ARB(Client &client, const Glx::SetClientInfo2ARB &request)
{
	cout
		<< "SetClientInfo2ARB" << endl
		<< "(" << endl
		<< "\t" "glx v"
			<< request.GetClientGlxVersion().Major << "."
			<< request.GetClientGlxVersion().Minor << ", "
			<< endl
		<< "\t" "..." ", " << endl
		<< "\t" "gl ext  \"" << utf8(request.GetGlExtensionsString()) << "\"" ", " << endl
		<< "\t" "glx ext \"" << utf8(request.GetGlxExtensionsString()) << "\"" << endl
		<< ")" << endl;

	client.GetTrueServer().SendWithoutExpectingReply(request);
}

void GlxRequestHandler::HandleUnknownRequest(Client &client, const Glx::Request &request)
{
	cout << "Unsupported Glx Minor Opcode: " << to_string(request.GetMinorOpcode()) << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);
}
