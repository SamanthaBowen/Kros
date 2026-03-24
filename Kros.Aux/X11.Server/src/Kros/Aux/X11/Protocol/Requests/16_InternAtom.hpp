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

#ifndef Kros_Aux_X11_Protocol_Requests_16_InternAtom_hpp
#define Kros_Aux_X11_Protocol_Requests_16_InternAtom_hpp

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Atoms/Atom.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class InternAtom final :
		public Request
	{
		public:
			class Reply;

			InternAtom(const Client &client, const LowProtocol::RawRequest &request);

			bool GetOnlyIfExists() const;
			const latin1 &GetName() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			bool mOnlyIfExists;
			latin1 mName;
			std::array<uint8_t, 2> mPad;
	};

	class InternAtom::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			uint32_t GetAtomId() const;
		private:
			std::array<uint8_t, 1> mPad0;
			uint32_t mAtomId;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline bool InternAtom::GetOnlyIfExists() const
	{
		return mOnlyIfExists;
	}

	inline const latin1 &InternAtom::GetName() const
	{
		return mName;
	}

	inline uint32_t InternAtom::Reply::GetAtomId() const
	{
		return mAtomId;
	}
}

#endif
