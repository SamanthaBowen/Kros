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

#include "interface.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Utils/Text/utf_view.hpp>

using namespace std;
using namespace Kros;
using namespace Kros::Utils::Text;
using namespace Kros::Core;

namespace
{
	Id MakeId(utf8_view domain, utf8_view path)
	{
		static const auto nil = boost::uuids::nil_generator()();

		return Id { nil, domain + utf8(u8".") + path };
	}
}

Interface Core::interface()
{
	static Core::Interface sInterface { MakeId(u8"dev.kros", u8"Kros.Core"), 1 };

	return sInterface;
}
