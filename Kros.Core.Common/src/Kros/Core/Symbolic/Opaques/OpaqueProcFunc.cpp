#include "OpaqueProcFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueProcFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

bool SymbolicTraits<OpaqueProcFunc>::Is(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueProcFuncImpl>>::Is(data);
}

OpaqueProcFunc SymbolicTraits<OpaqueProcFunc>::FromData(ObjectDataView data)
{
	return SymbolicTraits<shared_ptr<OpaqueProcFuncImpl>>::FromData(data);
}

ObjectData SymbolicTraits<OpaqueProcFunc>::ToData(const OpaqueProcFunc& obj)
{
	return SymbolicTraits<shared_ptr<Opaque>>::ToData(obj);
}

string OpaqueProcFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}
