#ifndef Unicorn_Aux_X11_Protocol_Request_hpp
#define Unicorn_Aux_X11_Protocol_Request_hpp

#include <optional>

#include "../MajorOpcode.hpp"
#include "Unicorn/Aux/X11/LowProtocol/Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;
	class TrueServer;

	namespace Protocol
	{
		/*
			Request X11 Format:
				MajorOpcode MajorOpcode
				uint8 Data0
				uint16 WordCount
				? Additional
		*/

		class Request
		{
			friend class X11::Client;
			friend class X11::TrueServer;

			public:
				Request();

				std::optional<uint64_t> GetSequenceNumber() const;
				MajorOpcode GetMajorOpcode() const;
				const LowProtocol::Blob<1> &GetData0() const;
				const LowProtocol::Blob<LowProtocol::ArbitrarySize> &GetData1() const;
			private:
				std::optional<uint64_t> mSequenceNumber;
				MajorOpcode mMajorOpcode;
				LowProtocol::Blob<1> mData;
				// TODO: Support Big Requests.
				LowProtocol::Blob<LowProtocol::ArbitrarySize> mAdditional;
		};

		inline Request::Request() :
			mSequenceNumber(std::nullopt),
			mMajorOpcode(),
			mData(),
			mAdditional()
		{
		}

		inline std::optional<uint64_t> Request::GetSequenceNumber() const
		{
			return mSequenceNumber;
		}

		inline MajorOpcode Request::GetMajorOpcode() const
		{
			return mMajorOpcode;
		}

		inline const LowProtocol::Blob<1> &Request::GetData0() const
		{
			return mData;
		}

		inline const LowProtocol::Blob<LowProtocol::ArbitrarySize> &Request::GetData1() const
		{
			return mAdditional;
		}
	}
}
}
}

#endif
