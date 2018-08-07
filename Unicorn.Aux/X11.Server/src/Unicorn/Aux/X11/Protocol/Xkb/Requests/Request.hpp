#ifndef Unicorn_Aux_X11_Protocol_Xkb_Requests_Request_hpp
#define Unicorn_Aux_X11_Protocol_Xkb_Requests_Request_hpp

#include "Unicorn/Aux/X11/Protocol/Request.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"

#include "../MinorOpcode.hpp"

namespace Unicorn::Aux::X11::Protocol::Xkb
{
	// TODO: Split into Xkb::Request base class and Xkb::UnknownRequest final class
	class Request final :
		public Protocol::Request
	{
		public:
			Request(const Client &client, const LowProtocol::RawRequest &request);

			MinorOpcode GetMinorOpcode() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			MinorOpcode mMinorOpcode;
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mData1;
	};

	inline MinorOpcode Request::GetMinorOpcode() const
	{
		return mMinorOpcode;
	}
}

#endif
