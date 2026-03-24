/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_X11_Protocol_Requests_78_CreateColormap_hpp
#define Kros_Aux_X11_Protocol_Requests_78_CreateColormap_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Resources/Colormap.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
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
