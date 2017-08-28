#include "RootPermission.hpp"

#include <tuple>

using namespace std;
using namespace boost;

using namespace Unicorn::Core::Permissions;

any RootPermission::GetSubdata() const
{
	return make_tuple();
}

bool RootPermission::ImpliedByNonRoot(const Permission &other) const
{
	return false;
}
