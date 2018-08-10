#ifndef Unicorn_Aux_X11_Protocol_Glx_Requests_UnknownRequest_hpp
#define Unicorn_Aux_X11_Protocol_Glx_Requests_UnknownRequest_hpp

#include "Unicorn/Aux/X11/Protocol/Reply.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Request.hpp"

namespace Unicorn::Aux::X11::Protocol::Glx
{
	class UnknownRequest final :
		public Glx::Request
	{
		public:
			UnknownRequest(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mData1;
	};
}

#endif
