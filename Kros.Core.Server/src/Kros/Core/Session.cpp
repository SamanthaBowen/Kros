#include "Session.hpp"

#include <Kros/Core/detail/symbols.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

Symbol Session::symbol()
{
	return symbols::Session::symbol();
}

OpaqueClass Session::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<Session>();

	return gSymbolicType;
}

Session::Session(ActivateSessionIntent intent) :
	Opaque(symbolic_type()),
	Service(move(intent))
{
}
