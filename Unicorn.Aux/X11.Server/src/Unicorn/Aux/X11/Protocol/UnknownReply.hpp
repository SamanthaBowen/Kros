#ifndef Unicorn_Aux_X11_Protocol_UnknownReply_hpp
#define Unicorn_Aux_X11_Protocol_UnknownReply_hpp

#include "Reply.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class UnknownReply final :
		public Reply
	{
		public:
			UnknownReply(const Client &client, const LowProtocol::RawReply &reply);
		protected:
			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
		private:
			LowProtocol::Blob<1> mData0;
			LowProtocol::Blob<24> mData1;
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mDataAdditional;
	};
}
}
}
}

#endif
