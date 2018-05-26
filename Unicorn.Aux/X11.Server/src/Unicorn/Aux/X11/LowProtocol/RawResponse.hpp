#ifndef Unicorn_Aux_X11_LowProtocol_RawResponse_hpp
#define Unicorn_Aux_X11_LowProtocol_RawResponse_hpp

#include <variant>

#include "RawReply.hpp"
#include "RawError.hpp"
#include "RawEvent.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace LowProtocol
{
	using RawResponse =
		std::variant
		<
			RawReply,
			RawError,
			RawEvent
		>;

	using RawResponsePtr =
		std::variant
		<
			std::unique_ptr<RawReply>,
			std::unique_ptr<RawError>,
			std::unique_ptr<RawEvent>
		>;
}
}
}
}

#endif
