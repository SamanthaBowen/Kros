#ifndef Unicorn_Aux_X11_Protocol_Xkb_Requests_000_UseExtension_hpp
#define Unicorn_Aux_X11_Protocol_Xkb_Requests_000_UseExtension_hpp

#include "Unicorn/Aux/X11/Version.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Xkb/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Xkb
{
	class UseExtension final :
		public Xkb::Request
	{
		public:
			class Reply;

			UseExtension(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeXkb(const Client &client) const override;
		private:
			Version2s mWantedExtensionVersion;
	};

	class UseExtension::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;
		private:
			bool mSupported;
			Version2s mServerExtensionVersion;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};
}

#endif
