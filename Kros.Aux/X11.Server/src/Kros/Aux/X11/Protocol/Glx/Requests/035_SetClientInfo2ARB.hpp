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

#ifndef Kros_Aux_X11_Protocol_Glx_Requests_035_SetClientInfo2ARB_hpp
#define Kros_Aux_X11_Protocol_Glx_Requests_035_SetClientInfo2ARB_hpp

#include <vector>

#include "Kros/Aux/X11/Version.hpp"
#include "Kros/Aux/X11/GlContextVersion.hpp"

#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Request.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	class SetClientInfo2ARB final :
		public Glx::Request
	{
		public:
			SetClientInfo2ARB(Client &client, const LowProtocol::RawRequest &request);

			Version2i GetClientGlxVersion() const;
			const std::vector<GlContextVersionMask> &GetContextVersions() const;
			const std::string &GetGlExtensionsString() const;
			const std::string &GetGlxExtensionsString() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Version2i mClientGlxVersion;
			std::vector<GlContextVersionMask> mContextVersions;

			// TODO: Figure out text encoding.
			std::string mGlExtensionsString;
			std::string mGlxExtensionsString;
	};

	inline Version2i SetClientInfo2ARB::GetClientGlxVersion() const
	{
		return mClientGlxVersion;
	}

	inline const std::vector<GlContextVersionMask> &SetClientInfo2ARB::GetContextVersions() const
	{
		return mContextVersions;
	}

	inline const std::string &SetClientInfo2ARB::GetGlExtensionsString() const
	{
		return mGlExtensionsString;
	}

	inline const std::string &SetClientInfo2ARB::GetGlxExtensionsString() const
	{
		return mGlxExtensionsString;
	}
}

#endif
