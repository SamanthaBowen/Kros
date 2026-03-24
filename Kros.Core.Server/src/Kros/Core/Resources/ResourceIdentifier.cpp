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

#include "ResourceIdentifier.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;

ResourceIdentifier::ResourceIdentifier(uri uri) :
	mUri(uri)
{
}

ResourceIdentifier::operator Utils::uri() const
{
	return mUri;
}

utf8 ResourceIdentifier::GetScheme() const
{
	return mUri.scheme();
}

optional<uriauthority_view> ResourceIdentifier::GetAuthority() const
{
	return mUri.authority();
}

uripath_view ResourceIdentifier::GetPath() const
{
	return mUri.path();
}
