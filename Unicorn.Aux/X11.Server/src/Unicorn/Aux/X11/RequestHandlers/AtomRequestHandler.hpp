#ifndef Unicorn_Aux_X11_RequestHandlers_AtomRequestHandler_hpp
#define Unicorn_Aux_X11_RequestHandlers_AtomRequestHandler_hpp

#include "../RequestHandler.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class AtomRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Request &request) override;
		private:
			void HandleInternAtom(Client &client, const Request &request);
			void HandleGetAtomName(Client &client, const Request &request);
	};
}
}
}

#endif
