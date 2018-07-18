#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp

#include <memory>
#include <unordered_map>
#include "../RequestHandler.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class DispatchingRequestHandler :
		public RequestHandler
	{
		public:
			DispatchingRequestHandler();

			virtual void Handle(Client &client, const Protocol::Request &request) override;
			void AddHandler(MajorOpcode majorOpcode, std::unique_ptr<RequestHandler> subhandler);
		private:
			std::unordered_map<MajorOpcode, std::unique_ptr<RequestHandler>> mSubhandlers;
	};
}
}
}
}

#endif
