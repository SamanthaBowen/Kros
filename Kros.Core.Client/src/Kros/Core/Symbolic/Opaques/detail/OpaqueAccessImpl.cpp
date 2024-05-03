#include "OpaqueAccessImpl.hpp"

#include <utility>

#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueAccessImpl::~OpaqueAccessImpl()
{
	if (auto id = mStub.GetId())
		OpaqueManager::ReleaseAccess(id);
}
