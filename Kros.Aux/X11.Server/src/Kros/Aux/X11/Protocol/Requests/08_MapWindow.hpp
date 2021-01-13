#ifndef Kros_Aux_X11_Protocol_Requests_08_MapWindow_hpp
#define Kros_Aux_X11_Protocol_Requests_08_MapWindow_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Resources/Window.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class MapWindow final :
		public Request
	{
		public:
			class Reply;

			MapWindow(Client &client, const LowProtocol::RawRequest &request);

			Window *GetWindow() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint8_t mPad;
			Window *mWindow;
	};

	inline Window *MapWindow::GetWindow() const
	{
		return mWindow;
	}
}

#endif
