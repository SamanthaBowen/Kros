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

#include "12_ConfigureWindow.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

// TODO: This code has been copied too many times. Move to BlobIo.
namespace
{
	template <typename T>
	void Read32(BlobReader &reader, T &in)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				reader.Read((uint32_t&)(in));
			else
				reader.Read(in);
		}
		else
		{
			uint32_t val;
			reader.Read(val);
			in = T(val);
		}
	}

	template <typename T>
	void Read32(BlobReader &reader, optional<T> &in)
	{
		in.emplace();
		Read32(reader, *in);
	}

	template <typename T>
	void Write32(BlobWriter &writer, T out)
	{
		if constexpr(sizeof(T) == sizeof(uint32_t))
		{
			if constexpr (is_enum_v<T>)
				writer.Write(uint32_t(out));
			else
				writer.Write(out);
		}
		else
			writer.Write(uint32_t(out));
	}

	template <typename T>
	void Write32(BlobWriter &writer, const optional<T> &out)
	{
		Write32(writer, *out);
	}
}

ConfigureWindow::ConfigureWindow(Client &client, const RawRequest &request) :
	Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mPad);

	uint32_t windowId;
	uint16_t mask;

	BlobReader reader1(request.Data1, endian);
	reader1.Read(windowId);
	reader1.Read(mask);
	reader1.ReadPad(2);

	if (mask & (1 << 0))
		Read32(reader1, mX);
	if (mask & (1 << 1))
		Read32(reader1, mY);
	if (mask & (1 << 2))
		Read32(reader1, mWidth);
	if (mask & (1 << 3))
		Read32(reader1, mHeight);
	if (mask & (1 << 4))
		Read32(reader1, mBorderThickness);
	if (mask & (1 << 5))
	{
		uint32_t siblingId;
		Read32(reader1, siblingId);
		mSibling = client.GetServer().GetWindow(siblingId);
	}
	if (mask & (1 << 6))
		Read32(reader1, mStackMode);

	mWindow = client.GetServer().GetWindow(windowId);
}

unique_ptr<RawRequest> ConfigureWindow::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mPad);

	BlobWriter writer1(endian);
	writer1.Write(mWindow ? mWindow->GetId() : 0);

	uint16_t mask = 0;

	if (mX)
		mask |= (1 << 0);
	if (mY)
		mask |= (1 << 1);
	if (mWidth)
		mask |= (1 << 2);
	if (mHeight)
		mask |= (1 << 3);
	if (mBorderThickness)
		mask |= (1 << 4);
	if (mSibling)
		mask |= (1 << 5);
	if (mStackMode)
		mask |= (1 << 6);

	writer1.Write(mask);
	writer1.WritePad(2);

	if (mask & (1 << 0))
		Write32(writer1, mX);
	if (mask & (1 << 1))
		Write32(writer1, mY);
	if (mask & (1 << 2))
		Write32(writer1, mWidth);
	if (mask & (1 << 3))
		Write32(writer1, mHeight);
	if (mask & (1 << 4))
		Write32(writer1, mBorderThickness);
	if (mask & (1 << 5))
		Write32(writer1, *mSibling ? (*mSibling)->GetId() : 0);
	if (mask & (1 << 6))
		Write32(writer1, mStackMode);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = writer1.Build();

	return rawRequest;
}
