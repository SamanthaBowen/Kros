#include "RuntimeSetup.hpp"

#include <Kros/Core/detail/symbols.hpp>

using namespace std;
using namespace Kros::Core;

Symbol RuntimeSetup::symbol()
{
	return detail::symbols::RuntimeSetup::symbol();
}

ConceptClass RuntimeSetup::symbolic_type()
{
	return detail::symbols::RuntimeSetup::value();
}
