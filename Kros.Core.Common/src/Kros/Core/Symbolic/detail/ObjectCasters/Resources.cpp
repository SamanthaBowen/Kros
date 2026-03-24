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

#include "Resources.hpp"

#include "Kros/Utils/Resources/uri.hpp"
#include "Kros/Core/Symbolic/Object.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool ObjectCaster<filesystem::path>::Is(const Object& obj)
{
	return object_cast<uri>(obj).scheme() == "file";
}

filesystem::path ObjectCaster<filesystem::path>::FromObject(const Object& obj)
{
	return filesystem::path(object_cast<uri>(obj));
}

Object ObjectCaster<filesystem::path>::ToObject(const filesystem::path& val)
{
	return uri(val);
}
