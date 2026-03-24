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

#ifndef Kros_Aux_X11_Protocol_Requests_98_QueryExtension_hpp
#define Kros_Aux_X11_Protocol_Requests_98_QueryExtension_hpp

#include "Kros/Aux/X11/latin1.hpp"

#include "../Request.hpp"
#include "../Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class QueryExtension final :
		public Request
	{
		public:
			class Reply;

			QueryExtension(const Client &client, const LowProtocol::RawRequest &request);

			const latin1 &GetName() const;
		protected:
			virtual std::unique_ptr<LowProtocol::RawRequest> Serialize(const Client &client) const override;
		private:
			std::array<uint8_t, 1> mPad0;
			std::array<uint8_t, 2> mPad1;
			latin1 mName;
	};

	class QueryExtension::Reply final :
		public Protocol::Reply
	{
		public:
			Reply(Client &client, const LowProtocol::RawReply &reply);
			virtual ~Reply() = default;

			bool GetIsPresent() const;
			MajorOpcode GetMajorOpcode() const;
			ResponseType GetEventCodesBase() const;
			ErrorCode GetErrorCodesBase() const;
		private:
			std::array<uint8_t, 1> mPad0;
			bool mIsPresent;
			MajorOpcode mMajorOpcode;
			ResponseType mEventCodesBase;
			ErrorCode mErrorCodesBase;
			std::array<uint8_t, 20> mPad1;

			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
	};

	inline const latin1 &QueryExtension::GetName() const
	{
		return mName;
	}

	inline bool QueryExtension::Reply::GetIsPresent() const
	{
		return mIsPresent;
	}

	inline MajorOpcode QueryExtension::Reply::GetMajorOpcode() const
	{
		return mMajorOpcode;
	}

	inline ResponseType QueryExtension::Reply::GetEventCodesBase() const
	{
		return mEventCodesBase;
	}

	inline ErrorCode QueryExtension::Reply::GetErrorCodesBase() const
	{
		return mErrorCodesBase;
	}
}

#endif
