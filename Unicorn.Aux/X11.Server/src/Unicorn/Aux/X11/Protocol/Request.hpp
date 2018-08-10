#ifndef Unicorn_Aux_X11_Protocol_Request_hpp
#define Unicorn_Aux_X11_Protocol_Request_hpp

#include "MajorOpcode.hpp"
#include "Unicorn/Aux/X11/LowProtocol/RawRequest.hpp"

namespace Unicorn::Aux::X11
{
	class Client;

	namespace LowProtocol
	{
		struct RawRequest;
	}

	namespace Protocol
	{
		class Request
		{
			public:
				virtual ~Request() = default;

				uint64_t GetSequenceNumber() const;
				MajorOpcode GetMajorOpcode() const;
				virtual uint8_t GetMinorOpcodeByte() const;

				virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const = 0;
			protected:
				Request(const Client &client, const LowProtocol::RawRequest &request);
			private:
				uint64_t mSequenceNumber;
				MajorOpcode mMajorOpcode;
		};

		inline uint64_t Request::GetSequenceNumber() const
		{
			return mSequenceNumber;
		}

		inline MajorOpcode Request::GetMajorOpcode() const
		{
			return mMajorOpcode;
		}
	}
}

#endif
