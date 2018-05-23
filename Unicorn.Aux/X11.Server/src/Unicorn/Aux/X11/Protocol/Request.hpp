#ifndef Unicorn_Aux_X11_Protocol_Request_hpp
#define Unicorn_Aux_X11_Protocol_Request_hpp

#include <optional>

#include "../MajorOpcode.hpp"
#include "Blob.hpp"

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
		class Channel;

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
				const Blob<1> &GetData0() const;
				const Blob<ArbitrarySize> &GetData1() const;
			private:
				std::optional<uint64_t> mSequenceNumber;
				MajorOpcode mMajorOpcode;
				Blob<1> mData;
				// TODO: Support Big Requests.
				Blob<ArbitrarySize> mAdditional;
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

		inline const Blob<1> &Request::GetData0() const
		{
			return mData;
		}

		inline const Blob<ArbitrarySize> &Request::GetData1() const
		{
			return mAdditional;
		}
	}
}
}
}

#endif
