#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_035_SetClientInfo2ARB_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_035_SetClientInfo2ARB_hpp

#include <vector>

#include "Unicorn/Aux/X11/Version.hpp"

#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	class SetClientInfo2ARB final :
		public Glx::Request
	{
		public:
			SetClientInfo2ARB(Client &client, const LowProtocol::RawRequest &request);

			Version2i GetClientGlxVersion() const;
			// TODO: Profiles
			const std::string &GetGlExtensionsString() const;
			const std::string &GetGlxExtensionsString() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Version2i mClientGlxVersion;
			std::vector<GlProfiles> mProfiles;

			// TODO: Figure out text encoding.
			std::string mGlExtensionsString;
			std::string mGlxExtensionsString;
	};

	inline Version2i SetClientInfo2ARB::GetClientGlxVersion() const
	{
		return mClientGlxVersion;
	}

	// TODO: Profiles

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
