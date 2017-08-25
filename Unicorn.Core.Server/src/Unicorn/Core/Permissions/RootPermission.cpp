#include "RootPermission.hpp"

using namespace std;
using namespace boost;

using namespace Unicorn::Core::Permission;

any RootPermission::GetSubdata() const
{
	return make_tuple();
}

bool RootPermission::ImpliedByNonRoot(const Permission &other) const
{
	return false;
}
