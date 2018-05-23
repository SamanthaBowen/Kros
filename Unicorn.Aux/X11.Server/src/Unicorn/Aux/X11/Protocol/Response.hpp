#ifndef Unicorn_Aux_X11_Protocol_Response_hpp
#define Unicorn_Aux_X11_Protocol_Response_hpp

#include <optional>
#include <variant>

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
		enum class ResponseType :
			uint8_t
		{
			Error = 0,
			Reply = 1,
			// TODO: KeyPress...MappingNotify
			GenericEvent = 35,
		};

		/*
			Response X11 Format:
				Header
					ResponseType Type
					uint8 Data0
					uint16 SequencePart
				Reply
					uint32 AdditionalWordCount
					uint8[24] Data
					? Additional
				Error
					uint32 ResourceId
					uint16 MinorOpcode
					uint8 MajorOpcode
					uint8[21] Pad
					uint32 Sequence
				Event
					uint8[28] Data
		*/
		class Response
		{
			friend class X11::Client;
			friend class X11::TrueServer;

			public:
				Response();

				uint64_t GetSequenceNumber() const;
			private:
				struct ReplyData
				{
					LowProtocol::Blob<24> Data1;
					LowProtocol::Blob<LowProtocol::ArbitrarySize> DataAdditional;
				};

				struct ErrorData
				{
					uint32_t ResourceId;
					MajorOpcode MajorOpcode;
					uint16_t MinorOpcode;
					LowProtocol::Blob<1> Pad0;
					LowProtocol::Blob<20> Pad1;
				};

				struct EventData
				{
					LowProtocol::Blob<28> Data1;
				};

				ResponseType mType;
				LowProtocol::Blob<1> mData0;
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
