#include "System.hpp"

#include <Kros/Core/interface.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

System::System() :
	Domain(nullptr),
	mInterfaceRegistrationStandard(RegisterInterfaceDefinition(Standard::definition())),
	mInterfaceRegistrationKrosCore(RegisterInterfaceDefinition(Kros::Core::definition()))
{
}
