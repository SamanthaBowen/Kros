#include "System.hpp"

#include <Kros/Core/interface.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Intents;

Symbol System::symbol()
{
	return symbols::System::symbol();
}

OpaqueClass System::symbolic_type()
{
	static const OpaqueClass gSymbolicType = OpaqueClass::Export<System>();

	return gSymbolicType;
}

System::System(ActivateSystemIntent intent) :
	Opaque(symbolic_type()),
	Domain(nullptr),
	Service(move(intent)),
	mInterfaceRegistrationStandard(RegisterInterfaceDefinition(Standard::definition())),
	mInterfaceRegistrationKrosCore(RegisterInterfaceDefinition(Kros::Core::definition()))
{
}
