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

#ifndef Kros_Aux_X11_Protocol_Errors_UnknownError_hpp
#define Kros_Aux_X11_Protocol_Errors_UnknownError_hpp

#include "../Error.hpp"

namespace Kros::Aux::X11::Protocol
{
	class UnknownError final :
		public Error
	{
		public:
			UnknownError(const Client &client, const LowProtocol::RawError &error);
		protected:
			virtual std::unique_ptr<LowProtocol::RawError> SerializeError(const Client &client) const override;
		private:
			LowProtocol::Blob<1> mPad0;
			LowProtocol::Blob<20> mPad1;
	};
}

#endif
