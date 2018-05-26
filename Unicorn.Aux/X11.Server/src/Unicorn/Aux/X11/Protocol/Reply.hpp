#ifndef Unicorn_Aux_X11_Protocol_Reply_hpp
#define Unicorn_Aux_X11_Protocol_Reply_hpp

#include "Response.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Reply :
		public Response
	{
		public:
			virtual ~Reply() = default;

			virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const override final;
		protected:
			Reply(const Client &client, const LowProtocol::RawReply &reply);

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const = 0;
	};
}
}
}
}

#endif
