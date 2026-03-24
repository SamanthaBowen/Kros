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

#ifndef Kros_Aux_X11_Protocol_Errors_UnknownEvent_hpp
#define Kros_Aux_X11_Protocol_Errors_UnknownEvent_hpp

#include "../Event.hpp"

namespace Kros::Aux::X11::Protocol
{
	class UnknownEvent final :
		public Event
	{
		public:
			UnknownEvent(const Client &client, const LowProtocol::RawEvent &event);
		protected:
			virtual std::unique_ptr<LowProtocol::RawEvent> SerializeEvent(const Client &client) const override;
		private:
			LowProtocol::Blob<1> mData0;
			LowProtocol::Blob<2> mSequenceNumberPartBlob;
			LowProtocol::Blob<28> mData1;
	};
}

#endif
