#ifndef Unicorn_Aux_X11_LowProtocol_RawRequest_hpp
#define Unicorn_Aux_X11_LowProtocol_RawRequest_hpp

#include "../MajorOpcode.hpp"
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
		Request X11 Format:
			MajorOpcode MajorOpcode
			uint8 Data0
			uint16 WordCount
			? Additional
	*/
	class RawRequest
	{
		public:
			uint64_t SequenceNumber;
			MajorOpcode MajorOpcode;
			Blob<1> Data0;
			Blob<LowProtocol::ArbitrarySize> Data1;
	};
}
}
}
}

#endif
