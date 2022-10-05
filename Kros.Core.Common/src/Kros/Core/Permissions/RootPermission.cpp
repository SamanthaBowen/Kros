#include "RootPermission.hpp"

using namespace std;
using namespace Kros::Core;

bool RootPermission::ImpliedByNonRoot(const Permission &other) const
{
	return false;
}
