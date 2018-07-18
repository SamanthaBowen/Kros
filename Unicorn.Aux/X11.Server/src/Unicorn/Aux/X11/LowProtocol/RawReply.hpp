#ifndef Unicorn_Aux_X11_LowProtocol_RawReply_hpp
#define Unicorn_Aux_X11_LowProtocol_RawReply_hpp

#include "Blob.hpp"
#include "../Protocol/ResponseType.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace LowProtocol
{
	/*
		Reply X11 Format:
			Header
				ResponseType Type
				uint8 Data0
				uint16 SequencePart
			Body
				uint32 AdditionalWordCount
				uint8[24] Data
				? Additional
	*/
	struct RawReply
	{
		Protocol::ResponseType Type;
		Blob<1> Data0;
		uint16_t SequenceNumberPart;
		LowProtocol::Blob<24> Data1;
		LowProtocol::Blob<LowProtocol::ArbitrarySize> DataAdditional;
	};
}
}
}
}

#endif
