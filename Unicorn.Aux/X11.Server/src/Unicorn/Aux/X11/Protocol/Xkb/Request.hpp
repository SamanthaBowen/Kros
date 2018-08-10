#ifndef Unicorn_Aux_X11_Protocol_Xkb_Request_hpp
#define Unicorn_Aux_X11_Protocol_Xkb_Request_hpp

#include "Unicorn/Aux/X11/Protocol/Request.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"

#include "MinorOpcode.hpp"

namespace Unicorn::Aux::X11::Protocol::Xkb
{
	class Request :
		public Protocol::Request
	{
		public:
			static MinorOpcode GetMinorOpcode(const LowProtocol::RawRequest &request);

			Request(const Client &client, const LowProtocol::RawRequest &request);

			MinorOpcode GetMinorOpcode() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override final;
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeXkb(const Client &client) const = 0;
		private:
			MinorOpcode mMinorOpcode;

			virtual uint8_t GetMinorOpcodeByte() const override final;
	};

	inline MinorOpcode Request::GetMinorOpcode() const
	{
		return mMinorOpcode;
	}
}

#endif
