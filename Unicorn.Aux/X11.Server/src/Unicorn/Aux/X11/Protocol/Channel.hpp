#ifndef Unicorn_Aux_X11_Protocol_Channel_hpp
#define Unicorn_Aux_X11_Protocol_Channel_hpp

#include <functional>
#include <memory>
#include <string>

#include <boost/endian/conversion.hpp>

#include "Blob.hpp"
#include "SetupRequest.hpp"
#include "Request.hpp"
#include "Response.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	namespace Protocol
	{
		class Channel
		{
			public:
				Channel
				(
					std::function<bool(void *buf, size_t size)> tryRead,
					std::function<void(const void *buf, size_t size)> write
				);

				boost::endian::order GetEndian() const;

				SetupRequest ReceiveSetupRequest();
				void SendSetupRequest(const SetupRequest &setupRequest);

				bool TryReceiveRequest(Request &request);
				void SendRequest(const Request &request);

				bool TryReceiveResponse(Response &response);
				void SendResponse(const Response &response);

				Blob<ArbitrarySize> Receive(size_t messageSize);
				bool TryReceive(size_t messageSize, Blob<ArbitrarySize> &out);
				void Send(const Blob<ArbitrarySize> &blob);
			private:
				std::function<bool(void *buf, size_t size)> mTryRead;
				std::function<void(const void *buf, size_t size)> mWrite;
				boost::endian::order mEndian;

				uint64_t mRequestSequenceNumber;

				template <size_t Size>
				Blob<Size> Receive();
		};

		inline boost::endian::order Channel::GetEndian() const
		{
			return mEndian;
		}
	}
}
}
}

#endif
