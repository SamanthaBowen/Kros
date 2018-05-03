#ifndef Unicorn_Aux_X11_RequestHandler_hpp
#define Unicorn_Aux_X11_RequestHandler_hpp

#include <memory>
#include <Unicorn/Utils/Text/utf.hpp>

#include "MajorOpcode.hpp"
#include "Protocol/Blob.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	struct Request
	{
		MajorOpcode MajorOpcode;
		Protocol::Blob<1> Data;
		Protocol::Blob<Protocol::ArbitrarySize> Additional;
	};

	class RequestHandler
	{
		public:
			virtual ~RequestHandler() = default;

			virtual void Handle(Client &client, const Request &request) = 0;
	};
}
}
}

#endif
