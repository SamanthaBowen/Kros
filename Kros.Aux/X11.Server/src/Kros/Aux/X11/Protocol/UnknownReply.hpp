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

#ifndef Kros_Aux_X11_Protocol_UnknownReply_hpp
#define Kros_Aux_X11_Protocol_UnknownReply_hpp

#include "Reply.hpp"

namespace Kros::Aux::X11::Protocol
{
	class UnknownReply final :
		public Reply
	{
		public:
			UnknownReply(const Client &client, const LowProtocol::RawReply &reply);
		protected:
			virtual std::unique_ptr<LowProtocol::RawReply> SerializeReply(const Client &client) const override final;
		private:
			LowProtocol::Blob<1> mData0;
			LowProtocol::Blob<LowProtocol::ArbitrarySize> mData1;
	};
}

#endif
