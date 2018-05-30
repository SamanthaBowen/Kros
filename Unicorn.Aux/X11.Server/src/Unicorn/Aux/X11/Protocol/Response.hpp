#ifndef Unicorn_Aux_X11_Protocol_Response_hpp
#define Unicorn_Aux_X11_Protocol_Response_hpp

#include "../ResponseType.hpp"
#include "Unicorn/Aux/X11/LowProtocol/RawResponse.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	namespace Protocol
	{
		class Response
		{
			public:
				virtual ~Response() = default;

				ResponseType GetType() const;
				uint64_t GetSequenceNumber() const;

				virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const = 0;
			protected:
				Response(const Client &client, const LowProtocol::RawError &error);
				Response(const Client &client, const LowProtocol::RawReply &reply);
				Response(const Client &client, const LowProtocol::RawEvent &event, uint64_t sequenceNumber);
			private:
				ResponseType mType;
				uint64_t mSequenceNumber;
		};

		inline ResponseType Response::GetType() const
		{
			return mType;
		}

		inline uint64_t Response::GetSequenceNumber() const
		{
			return mSequenceNumber;
		}
	}
}
}
}

#endif
