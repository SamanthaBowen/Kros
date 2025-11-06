#include "TestSession.hpp"

#include <iostream>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

TestSession::TestSession(ActivateSessionIntent intent) :
	// HACK: Just to get this working since Opaque is a virtual base.
	Opaque(Session::symbolic_type()),
	Session(move(intent))
{
}

void TestSession::RunConsole()
{
	// TODO: Listen for commands, including "exit".
}
