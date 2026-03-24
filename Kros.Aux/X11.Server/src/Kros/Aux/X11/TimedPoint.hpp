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

#ifndef Kros_Aux_X11_TimedPoint_hpp
#define Kros_Aux_X11_TimedPoint_hpp

#include <chrono>

#include "Point.hpp"

namespace Kros::Aux::X11
{
	class Server;

	namespace LowProtocol
	{
		class BlobReader;
		class BlobWriter;
	}

	/*
		X11 Format
			time TIMESTAMP
			point POINT
				x INT16
				y INT16
	*/
	struct TimedPoint
	{
		static void Read(Server &server, LowProtocol::BlobReader &reader, TimedPoint &in);
		static void Write(Server &server, LowProtocol::BlobWriter &reader, const TimedPoint &out);

		std::chrono::steady_clock::time_point Time;
		Point Point;
	};
}

#endif
