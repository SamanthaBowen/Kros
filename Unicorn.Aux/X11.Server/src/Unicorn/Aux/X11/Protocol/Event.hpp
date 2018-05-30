#ifndef Unicorn_Aux_X11_Protocol_Event_hpp
#define Unicorn_Aux_X11_Protocol_Event_hpp

#include "Response.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Event :
		public Response
	{
		public:
			virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const override final;
		protected:
			Event(const Client &client, const LowProtocol::RawEvent &event, uint64_t sequenceNumber);

			virtual std::unique_ptr<LowProtocol::RawEvent> SerializeEvent(const Client &client) const = 0;
	};
}
}
}
}

#endif
