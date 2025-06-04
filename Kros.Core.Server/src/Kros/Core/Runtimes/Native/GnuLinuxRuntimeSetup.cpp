#include "GnuLinuxRuntimeSetup.hpp"

#include <Kros/Core/detail/symbols.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::Native;

Symbol GnuLinuxRuntimeSetup::symbol()
{
	return detail::symbols::Native::GnuLinux::RuntimeSetup::symbol();
}

DataClass GnuLinuxRuntimeSetup::symbolic_type()
{
	return detail::symbols::Native::GnuLinux::RuntimeSetup::value();
}
