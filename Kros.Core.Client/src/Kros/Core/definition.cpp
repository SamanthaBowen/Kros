#include <Kros/Core/interface.hpp>

#include "Kros/Core/Context.hpp"

using namespace std;
using namespace Kros;
using namespace Kros::Core;

Core::InterfaceDefinition Core::definition()
{
	return *ThisDomain::TryGetInterfaceDefinition(Core::interface());
}
