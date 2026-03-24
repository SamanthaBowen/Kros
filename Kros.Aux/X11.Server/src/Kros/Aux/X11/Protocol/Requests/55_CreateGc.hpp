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

#ifndef Kros_Aux_X11_Protocol_Requests_55_CreateGc_hpp
#define Kros_Aux_X11_Protocol_Requests_55_CreateGc_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Resources/GraphicsContext.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class CreateGc final :
		public Request
	{
		public:
			class Reply;

			CreateGc(Client &client, const LowProtocol::RawRequest &request);

			uint32_t GetId() const;
			Drawable *GetDrawable() const;
			const GraphicsContextOptions &GetOptions() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			uint32_t mId;
			Drawable *mDrawable;
			GraphicsContextOptions mOptions;
	};

	inline uint32_t CreateGc::GetId() const
	{
		return mId;
	}

	inline Drawable *CreateGc::GetDrawable() const
	{
		return mDrawable;
	}

	inline const GraphicsContextOptions &CreateGc::GetOptions() const
	{
		return mOptions;
	}
}

#endif
