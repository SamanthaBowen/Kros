#ifndef Unicorn_Aux_X11_Protocol_Requests_UnknownRequest_hpp
#define Unicorn_Aux_X11_Protocol_Requests_UnknownRequest_hpp

#include "../Request.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class UnknownRequest final :
		public Request
	{
		public:
			UnknownRequest(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			LowProtocol::Blob<1> mData0;
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mData1;
	};
}
}
}
}

#endif
