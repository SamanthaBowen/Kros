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

#ifndef Kros_Aux_X11_Protocol_Glx_Requests_014_GetVisualConfigs_hpp
#define Kros_Aux_X11_Protocol_Glx_Requests_014_GetVisualConfigs_hpp

#include <vector>

#include "Kros/Aux/X11/Screen.hpp"
#include "Kros/Aux/X11/Visuals/VisualGlxInfo.hpp"

#include "Kros/Aux/X11/Protocol/Reply.hpp"
#include "Kros/Aux/X11/Protocol/Glx/Request.hpp"

namespace Kros::Aux::X11::Protocol::Glx
{
	class GetVisualConfigs final :
		public Glx::Request
	{
		public:
			class Reply;

			GetVisualConfigs(Client &client, const LowProtocol::RawRequest &request);

			Screen *GetScreen() const;
		protected:
			virtual LowProtocol::Blob<LowProtocol::ArbitrarySize> SerializeGlx(const Client &client) const override;
		private:
			Screen *mScreen;
	};

	class GetVisualConfigs::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			const std::vector<std::pair<Visual*, VisualGlxInfo>> &GetVisualGlxInfos() const;
		private:
			uint8_t mPad0;
			uint32_t mAttributeCountPerVisual;
			std::array<uint8_t, 16> mPad1;
			std::vector<std::pair<Visual*, VisualGlxInfo>> mVisualGlxInfoPairs;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline Screen *GetVisualConfigs::GetScreen() const
	{
		return mScreen;
	}

	inline const std::vector<std::pair<Visual*, VisualGlxInfo>> &GetVisualConfigs::Reply::GetVisualGlxInfos() const
	{
		return mVisualGlxInfoPairs;
	}
}

#endif
