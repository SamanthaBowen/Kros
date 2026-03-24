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

#include "TimedPoint.hpp"

#include "Server.hpp"
#include "detail/Timestamp.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::detail;
using namespace Kros::Aux::X11::LowProtocol;

void TimedPoint::Read(Server &server, BlobReader &reader, TimedPoint &in)
{
	Timestamp timestamp;

	reader.Read(timestamp);
	reader.Read(in.Point);

	in.Time = server.Deserialize(timestamp);
}

void TimedPoint::Write(Server &server, BlobWriter &writer, const TimedPoint &out)
{
	writer.Write(server.Serialize(out.Time));
	writer.Write(out.Point);
}
