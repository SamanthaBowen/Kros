#ifndef Unicorn_Aux_X11_ResponseType_hpp
#define Unicorn_Aux_X11_ResponseType_hpp

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	enum class ResponseType :
		uint8_t
	{
		Error = 0,
		Reply = 1,
		// TODO: KeyPress...MappingNotify
		GenericEvent = 35,
	};
}
}
}

#endif
