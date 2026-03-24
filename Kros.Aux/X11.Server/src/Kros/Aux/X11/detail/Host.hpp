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

#ifndef Kros_Aux_X11_detail_Host
#define Kros_Aux_X11_detail_Host

#include <array>
#include <string>
#include <vector>

namespace Kros::Aux::X11::detail
{
	enum class HostFamily :
		uint8_t
	{
		InternetV4			= 0,
		DecNet				= 1,
		Chaos				= 2,
		ServerInterpreted	= 5,
		InternetV6			= 6,
	};

	/*
		X11 Format:
			family			HostFamily
			addressLength	uint16
			address			uint8[addressLength]
	*/
	struct Host
	{
		HostFamily Family;
		std::vector<uint8_t> Address;
	};

	// TODO: Conversion between general host and specialized hosts.

	struct Ip4Host
	{
		std::array<uint8_t, 4> Address;
	};

	struct Ip6Host
	{
		std::array<uint8_t, 16> Address;
	};

	struct DecNetHost
	{
		std::array<uint8_t, 2> Address;
		// TODO: Decode as uint10 Node and uint6 Area.
	};

	struct ChaosHost
	{
		uint8_t Host;
		uint8_t Subnet;
	};

	struct ServerInterpreted
	{
		std::string AddressType;
		std::string Address;
	};
}

#endif
