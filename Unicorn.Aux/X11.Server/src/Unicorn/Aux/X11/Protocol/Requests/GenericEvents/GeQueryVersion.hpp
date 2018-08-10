#ifndef Unicorn_Aux_X11_Protocol_Requests_GenericEvents_GeQueryVersion_hpp
#define Unicorn_Aux_X11_Protocol_Requests_GenericEvents_GeQueryVersion_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Version.hpp"

#include "Unicorn/Aux/X11/Protocol/Request.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GeQueryVersion final :
		public Request
	{
		public:
			class Reply;

			GeQueryVersion(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			Version2s mClientVersion;
	};

	class GeQueryVersion::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;
		private:
			std::array<uint8_t, 1> mPad0;
			Version2s mVersion;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};
}

#endif
