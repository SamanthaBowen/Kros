#ifndef Unicorn_Aux_X11_Protocol_Response_hpp
#define Unicorn_Aux_X11_Protocol_Response_hpp

#include <optional>
#include <variant>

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
			struct ReplyData
			{
				Blob<24> Data1;
				Blob<ArbitrarySize> DataAdditional;
			};

			struct ErrorData
			{
				uint32_t ResourceId;
				MajorOpcode MajorOpcode;
				uint16_t MinorOpcode;
				Blob<1> Pad0;
				Blob<20> Pad1;
			};

			struct EventData
			{
				Blob<28> Data1;
			};

			ResponseType mType;
			Blob<1> mData0;
			uint64_t mSequenceNumber;
			std::variant<std::monostate, ReplyData, ErrorData, EventData> mDataSpecial;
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
