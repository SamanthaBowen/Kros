#include "MinorOpcode.hpp"

using namespace std;
using namespace Kros::Aux;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Xkb;

string Xkb::to_string(MinorOpcode obj)
{
	switch (obj)
	{
		case MinorOpcode::UseExtension:
			return "UseExtension";
		case MinorOpcode::SelectEvents:
			return "SelectEvents";
		case MinorOpcode::Bell:
			return "Bell";
		case MinorOpcode::GetState:
			return "GetState";
		case MinorOpcode::LatchLockState:
			return "LatchLockState";
		case MinorOpcode::GetControls:
			return "GetControls";
		case MinorOpcode::SetControls:
			return "SetControls";
	}

	return "Unknown(" + std::to_string(int(obj)) + ")";
}
