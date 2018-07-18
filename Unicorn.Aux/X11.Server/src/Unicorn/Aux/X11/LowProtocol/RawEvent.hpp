#ifndef Unicorn_Aux_X11_LowProtocol_RawEvent_hpp
#define Unicorn_Aux_X11_LowProtocol_RawEvent_hpp

#include "Blob.hpp"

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
				uint16 SequencePart (usually)
			Body
				uint8[28] Data
	*/
	struct RawEvent
	{
		Protocol::ResponseType Type;
		Blob<1> Data0;
		Blob<2> SequenceNumberPartBlob;
		LowProtocol::Blob<28> Data1;
	};
}
}
}
}

#endif
