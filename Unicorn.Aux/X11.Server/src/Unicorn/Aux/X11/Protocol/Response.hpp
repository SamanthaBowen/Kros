#ifndef Unicorn_Aux_X11_Protocol_Response_hpp
#define Unicorn_Aux_X11_Protocol_Response_hpp

#include <optional>

#include "Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class Channel;

	enum class ResponseType :
		uint8_t
	{
		Error = 0,
		Reply = 1,
		// TODO: KeyPress...MappingNotify
		GenericEvent = 35,
	};

	class Response
	{
		friend class Protocol::Channel;

		public:
			Response();

			uint64_t GetSequenceNumber() const;
		private:
			ResponseType mType;
			Blob<1> mData0;
			uint64_t mSequenceNumber;
			Blob<28> mData1;
			Blob<ArbitrarySize> mAdditional;
	};

	inline Response::Response()
	{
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
