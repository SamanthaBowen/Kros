#include "OpaqueProcFunc.hpp"

#include <Kros/Utils/Casts.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueProcFunc::OpaqueProcFunc(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueProcFuncImpl>(std::move(other)))
{
}

string OpaqueProcFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}
