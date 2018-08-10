#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_GlxRequestHandler_hpp

#include "../RequestHandler.hpp"

#include "Unicorn/Aux/X11/Protocol/Glx/Requests/007_QueryVersion.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Requests/014_GetVisualConfigs.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Requests/019_QueryServerString.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Requests/021_GetFBConfigs.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Requests/035_SetClientInfo2ARB.hpp"
#include "Unicorn/Aux/X11/Protocol/Glx/Requests/UnknownRequest.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class GlxRequestHandler :
		public RequestHandler
	{
		public:
			virtual void Handle(Client &client, const Protocol::Request &request) override;
		private:
			void HandleQueryVersion(Client &client, const Protocol::Glx::QueryVersion &request);
			void HandleGetVisualConfigs(Client &client, const Protocol::Glx::GetVisualConfigs &request);
			void HandleQueryServerString(Client &client, const Protocol::Glx::QueryServerString &request);
			void HandleGetFBConfigs(Client &client, const Protocol::Glx::GetFBConfigs &request);
			void HandleSetClientInfo2ARB(Client &client, const Protocol::Glx::SetClientInfo2ARB &request);
			void HandleUnknownRequest(Client &client, const Protocol::Glx::Request &request);
	};
}

#endif
