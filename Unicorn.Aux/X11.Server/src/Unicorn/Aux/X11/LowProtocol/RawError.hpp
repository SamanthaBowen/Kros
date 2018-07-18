#ifndef Unicorn_Aux_X11_LowProtocol_RawError_hpp
#define Unicorn_Aux_X11_LowProtocol_RawError_hpp

#include "Blob.hpp"
#include "../ErrorCode.hpp"
#include "../Protocol/MajorOpcode.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace LowProtocol
{
	/*
		Error X11 Format:
			Header
				ResponseType Type
				uint8 ErrorCode
				uint16 SequencePart
			Body
				uint32 ResourceId
				uint16 MinorOpcode
				uint8 MajorOpcode
				uint8[21] Pad
	*/
	struct RawError
	{
		Protocol::ResponseType Type;
		ErrorCode ErrorCode;
		uint16_t SequenceNumberPart;
		uint32_t ResourceId;
		Protocol::MajorOpcode MajorOpcode;
		uint16_t MinorOpcode;
		LowProtocol::Blob<1> Pad0;
		LowProtocol::Blob<20> Pad1;
	};
}
}
}
}

#endif
