#ifndef Kros_Sdk_Simulator_Controllers_RemoteSkeletonAuthority_hpp
#define Kros_Sdk_Simulator_Controllers_RemoteSkeletonAuthority_hpp

#include <string>
#include <Kros/Utils/Text/utf.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

namespace Kros::Sdk::Simulator::Controllers
{
	// TODO: Replace with UrlAuthority?
	//! \brief Represents the authority of a remote skeleton server location.
	struct RemoteSkeletonAuthority
	{
		// TODO: Make this an IP address or Host instead of string.
		Utils::Text::utf8 Host;

		Utils::Text::utf8 Passphrase;

		RemoteSkeletonAuthority(Utils::Text::utf8_view host, Utils::Text::utf8_view passphrase);
	};

	inline RemoteSkeletonAuthority::RemoteSkeletonAuthority
	(
		Utils::Text::utf8_view host,
		Utils::Text::utf8_view passphrase
	) :
		Host(host),
		Passphrase(passphrase)
	{
	}
}

#endif
