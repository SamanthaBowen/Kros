#include "OpaqueProcFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;

string OpaqueProcFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}
