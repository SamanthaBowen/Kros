#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_AtomRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_AtomRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "../Requests/16_InternAtom.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
namespace Protocol
{
	class AtomRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleInternAtom(Client &client, const Protocol::InternAtom &request);
			void HandleGetAtomName(Client &client, const Protocol::Request &request);
	};
}
}
}
}

#endif
