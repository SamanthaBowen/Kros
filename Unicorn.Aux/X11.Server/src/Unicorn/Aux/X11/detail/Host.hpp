#ifndef Unicorn_Aux_X11_detail_Host
#define Unicorn_Aux_X11_detail_Host

#include <array>
#include <string>
#include <vector>

namespace Unicorn::Aux::X11::detail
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
