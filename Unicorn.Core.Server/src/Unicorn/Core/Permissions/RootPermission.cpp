#include "RootPermission.hpp"

#include <tuple>
#include <variant>

using namespace std;
using namespace boost;

using namespace Unicorn::Core::Permissions;
using namespace Unicorn::Core::Symbolic;

Permission *RootPermission::clone() const&
{
	return new RootPermission();
}

Permission *RootPermission::clone() &&
{
	return new RootPermission();
}

SymbolicObject RootPermission::GetCanonicalArgument() const
{
	return monostate();
}

bool RootPermission::ImpliedByNonRoot(const Permission &other) const
{
	return false;
}
