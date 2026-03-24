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

#include "01_CreateWindow.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

CreateWindow::CreateWindow(Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mDepth);

	uint32_t parentId;
	uint16_t class_;
	uint32_t visualId;

	BlobReader reader1(request.Data1, endian);
	reader1.Read(mId);
	reader1.Read(parentId);
	reader1.Read(mPoint);
	reader1.Read(mSize);
	reader1.Read(mBorderThickness);
	reader1.Read(class_);
	reader1.Read(visualId);
	WindowOptions::Read(client.GetServer(), reader1, mOptions);

	mParent = client.GetServer().GetWindow(parentId);
	mClass = WindowClass(class_);
	mVisual = client.GetServer().GetVisual(visualId);
}

unique_ptr<RawRequest> CreateWindow::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mDepth);

	BlobWriter writer1(endian);
	writer1.Write(mId);
	writer1.Write(mParent ? mParent->GetId() : 0);
	writer1.Write(mPoint);
	writer1.Write(mSize);
	writer1.Write(mBorderThickness);
	writer1.Write(uint16_t(mClass));
	writer1.Write(mVisual ? mVisual->GetId() : 0);
	mOptions.Write(writer1);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}
