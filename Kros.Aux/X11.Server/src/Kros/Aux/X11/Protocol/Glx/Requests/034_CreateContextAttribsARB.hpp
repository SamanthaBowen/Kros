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

#ifndef Kros_Aux_X11_Protocol_Glx_Requests_034_CreateContextAttribsARB_hpp
#define Kros_Aux_X11_Protocol_Glx_Requests_034_CreateContextAttribsARB_hpp

#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Request.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	// TODO: Finish and Implement
	class CreateContextAttribsARB final :
		public Glx::Request
	{
		public:
			CreateContextAttribsARB(Client &client, const LowProtocol::RawRequest &request);

			uint32_t GetId() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			uint32_t mId;
			GlxFramebufferConfig *mFbConfig;
			? mShareContext;
			bool mDirect;
			std::vector<std::pair<uint32_t, uint32_t>> mAttributes;
	};

	inline uint32_t CreateContextAttribsARB::GetId() const
	{
		return mId;
	}
}

#endif
