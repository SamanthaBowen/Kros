#include "TimedPoint.hpp"

#include "Server.hpp"
#include "detail/Timestamp.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::detail;
using namespace Unicorn::Aux::X11::LowProtocol;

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
