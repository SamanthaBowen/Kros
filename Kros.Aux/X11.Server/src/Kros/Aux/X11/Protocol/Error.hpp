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

#ifndef Kros_Aux_X11_Protocol_Error_hpp
#define Kros_Aux_X11_Protocol_Error_hpp

#include "Response.hpp"

namespace Kros::Aux::X11::Protocol
{
	class Error :
		public Response
	{
		public:
			virtual LowProtocol::RawResponsePtr Serialize(const Client &client) const override final;

			ErrorCode GetErrorCode() const;
			uint32_t GetResourceId() const;
			MajorOpcode GetMajorOpcode() const;
			uint16_t GetMinorOpcode() const;
		protected:
			Error(const Client &client, const LowProtocol::RawError &error);

			virtual std::unique_ptr<LowProtocol::RawError> SerializeError(const Client &client) const = 0;
		private:
			ErrorCode mErrorCode;
			uint32_t mResourceId;
			MajorOpcode mMajorOpcode;
			uint16_t mMinorOpcode;
	};

	inline ErrorCode Error::GetErrorCode() const
	{
		return mErrorCode;
	}

	inline uint32_t Error::GetResourceId() const
	{
		return mResourceId;
	}

	inline MajorOpcode Error::GetMajorOpcode() const
	{
		return mMajorOpcode;
	}

	inline uint16_t Error::GetMinorOpcode() const
	{
		return mMinorOpcode;
	}
}

#endif
