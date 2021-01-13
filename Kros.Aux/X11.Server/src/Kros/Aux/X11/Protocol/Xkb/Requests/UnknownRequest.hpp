#ifndef Kros_Aux_X11_Protocol_Xkb_Requests_UnknownRequest_hpp
#define Kros_Aux_X11_Protocol_Xkb_Requests_UnknownRequest_hpp

#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Xkb/Request.hpp"

namespace Kros::Aux::X11::Protocol::Xkb
{
	class UnknownRequest final :
		public Xkb::Request
	{
		public:
			UnknownRequest(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeXkb(const Client &client) const override;
		private:
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mData1;
	};
}

#endif
