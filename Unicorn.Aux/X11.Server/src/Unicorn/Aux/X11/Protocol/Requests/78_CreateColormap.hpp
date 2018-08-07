#ifndef Unicorn_Aux_X11_Protocol_Requests_78_CreateColormap_hpp
#define Unicorn_Aux_X11_Protocol_Requests_78_CreateColormap_hpp

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Resources/Colormap.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Unicorn::Aux::X11::Protocol
{
	class CreateColormap final :
		public Request
	{
		public:
			class Reply;

			CreateColormap(Client &client, const LowProtocol::RawRequest &request);

			ColormapAllocationMode GetAllocationMode() const;
			uint32_t GetId() const;
			Window *GetWindow() const;
			Visual *GetVisual() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			ColormapAllocationMode mAllocationMode;
			uint32_t mId;
			Window *mWindow;
			Visual *mVisual;
	};

	inline ColormapAllocationMode CreateColormap::GetAllocationMode() const
	{
		return mAllocationMode;
	}

	inline uint32_t CreateColormap::GetId() const
	{
		return mId;
	}

	inline Window *CreateColormap::GetWindow() const
	{
		return mWindow;
	}

	inline Visual *CreateColormap::GetVisual() const
	{
		return mVisual;
	}
}

#endif
