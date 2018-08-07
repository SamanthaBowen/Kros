#ifndef Unicorn_Aux_X11_Protocol_Requests_BigRequests_BigReqEnable_hpp
#define Unicorn_Aux_X11_Protocol_Requests_BigRequests_BigReqEnable_hpp

#include "Unicorn/Aux/X11/latin1.hpp"

#include "Unicorn/Aux/X11/Protocol/Request.hpp"
#include "Unicorn/Aux/X11/Protocol/Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class BigReqEnable final :
		public Request
	{
		public:
			class Reply;

			BigReqEnable(const Client &client, const LowProtocol::RawRequest &request);
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
	};

	class BigReqEnable::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			uint32_t GetMaximumRequestLength() const;
		private:
			std::array<uint8_t, 1> mPad0;
			uint32_t mMaximumRequestLength;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline uint32_t BigReqEnable::Reply::GetMaximumRequestLength() const
	{
		return mMaximumRequestLength;
	}
}

#endif
