#ifndef Unicorn_Aux_X11_TimedPoint_hpp
#define Unicorn_Aux_X11_TimedPoint_hpp

#include <chrono>

#include "Point.hpp"

namespace Unicorn::Aux::X11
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
