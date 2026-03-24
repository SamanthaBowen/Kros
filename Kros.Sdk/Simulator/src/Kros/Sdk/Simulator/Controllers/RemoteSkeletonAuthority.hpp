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
