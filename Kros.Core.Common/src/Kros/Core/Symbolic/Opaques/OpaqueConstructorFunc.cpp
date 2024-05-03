#include "OpaqueConstructorFunc.hpp"

#include <Kros/Core/Symbolic/Opaques/OpaqueAccess.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueConstructorFuncImpl.hpp>

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueConstructorFunc Serializer<OpaqueConstructorFunc>::Read(array_view<uint8_t>& data, const ObjectDataMeta* meta)
{
	return OpaqueConstructorFunc(Serializer<shared_ptr<OpaqueConstructorFuncImpl>>::Read(data, meta));
}

void Serializer<OpaqueConstructorFunc>::Write(vector<uint8_t>& data, ObjectDataMeta* meta, const OpaqueConstructorFunc& obj)
{
	Serializer<shared_ptr<OpaqueConstructorFuncImpl>>::Write(data, meta, obj.mImpl);
}

string OpaqueConstructorFunc::to_string() const
{
	return OpaqueAccess(mImpl).to_string();
}

OpaqueConstructor OpaqueConstructorFunc::Apply(Object arg) const
{
	return OpaqueConstructor { *this, std::move(arg) };
}
