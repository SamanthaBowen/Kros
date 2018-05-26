#ifndef Unicorn_Aux_X11_Protocol_Errors_UnknownEvent_hpp
#define Unicorn_Aux_X11_Protocol_Errors_UnknownEvent_hpp

#include "../Event.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class UnknownEvent final :
		public Event
	{
		public:
			UnknownEvent(const Client &client, const LowProtocol::RawEvent &event);
		protected:
			virtual std::unique_ptr<LowProtocol::RawEvent> SerializeEvent(const Client &client) const override;
		private:
			LowProtocol::Blob<1> mData0;
			LowProtocol::Blob<2> mSequenceNumberPartBlob;
			LowProtocol::Blob<28> mData1;
	};
}
}
}
}

#endif
