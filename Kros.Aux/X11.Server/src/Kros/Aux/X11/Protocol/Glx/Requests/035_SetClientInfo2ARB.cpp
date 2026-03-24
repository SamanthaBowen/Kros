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

#include "035_SetClientInfo2ARB.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Glx;

SetClientInfo2ARB::SetClientInfo2ARB(Client &client, const RawRequest &request) :
	Glx::Request(client, request)
{
	BlobReader reader(request.Data1, client.GetEndian());

	uint32_t contextVersionsCount;
	uint32_t glExtsStringLength;
	uint32_t glxExtsStringLength;

	reader.Read(mClientGlxVersion);
	reader.Read(contextVersionsCount);
	reader.Read(glExtsStringLength);
	reader.Read(glxExtsStringLength);

	for (uint32_t cvi = 0; cvi < contextVersionsCount; ++cvi)
	{
		Version2i cvVersion;
		uint32_t cvProfileMask;

		reader.Read(cvVersion);
		reader.Read(cvProfileMask);

		mContextVersions.emplace_back(cvVersion, GlProfile(cvProfileMask));
	}

	mGlExtensionsString.resize(glExtsStringLength);
	reader.Read(mGlExtensionsString.data(), mGlExtensionsString.size());
	reader.Align(4);

	mGlxExtensionsString.resize(glxExtsStringLength);
	reader.Read(mGlxExtensionsString.data(), mGlxExtensionsString.size());
	reader.Align(4);
}

Blob<ArbitrarySize> SetClientInfo2ARB::SerializeGlx(const Client &client) const
{
	BlobWriter writer(client.GetEndian());

	writer.Write(mClientGlxVersion);
	writer.Write(uint32_t(mContextVersions.size()));
	writer.Write(uint32_t(mGlExtensionsString.size()));
	writer.Write(uint32_t(mGlxExtensionsString.size()));

	for (const auto &cv : mContextVersions)
	{
		writer.Write(Version2i(cv.Version));
		writer.Write(uint32_t(cv.ProfileMask));
	}

	writer.Write(mGlExtensionsString.data(), mGlExtensionsString.size());
	writer.Align(4);
	writer.Write(mGlxExtensionsString.data(), mGlxExtensionsString.size());
	writer.Align(4);

	return writer.Build();
}
