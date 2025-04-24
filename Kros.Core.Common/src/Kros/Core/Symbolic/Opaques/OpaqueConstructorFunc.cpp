#include "OpaqueConstructorFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueConstructorFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueConstructorFunc::OpaqueConstructorFunc(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueConstructorFuncImpl>(move(other)))
{
}

string OpaqueConstructorFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}

OpaqueConstructor OpaqueConstructorFunc::Apply(Object arg) const
{
	return OpaqueConstructor { *this, std::move(arg) };
}
