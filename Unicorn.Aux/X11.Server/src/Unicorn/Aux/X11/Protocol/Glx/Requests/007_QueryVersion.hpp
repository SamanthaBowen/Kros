#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_007_QueryVersion_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_007_QueryVersion_hpp

#include "Unicorn/Aux/X11/Version.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	class QueryVersion final :
		public Glx::Request
	{
		public:
			class Reply;

			QueryVersion(const Client &client, const LowProtocol::RawRequest &request);

			Version2i GetVersion() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Version2i mVersion;
	};

	class QueryVersion::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(const Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			Version2i GetVersion() const;
		private:
			uint8_t mPad0;
			Version2i mVersion;
			std::array<uint8_t, 16> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Version2i QueryVersion::GetVersion() const
	{
		return mVersion;
	}

	inline Version2i QueryVersion::Reply::GetVersion() const
	{
		return mVersion;
	}
}

#endif
