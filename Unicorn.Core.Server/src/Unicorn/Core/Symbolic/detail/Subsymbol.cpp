#include "Subsymbol.hpp"

using namespace std;
using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

Subsymbol::Subsymbol(Interface *interface, uint32_t supersymbolIndex, const std::string &name, uint32_t index) :
	Symbol(interface, supersymbolIndex, name, index)
{
}
